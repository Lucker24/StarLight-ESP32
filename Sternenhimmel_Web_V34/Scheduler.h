#pragma once
#include "AutoRules.h"
Rules rules{},savedRules{};
#include "NightMic.h"
constexpr unsigned FX_UNIT=65535;
uint32_t rulesRev=1;
struct LiveStatus {
  int clock=-1,sunset=-1,start=-1,season=0,mic=0,level=0,night=0,actualMode=0;
  bool evening=false,manual=false;
  unsigned loudTicks=0;
};
LiveStatus live;
bool userAction=false;
int testCmd=0;
bool micTaskAvailable=false;
// Manually chosen light mode, independently of scheduled effects and Off.
uint32_t lastManual=1;
void rememberManual(uint32_t mode){
  if(mode>5 || mode==lastManual)return;
  // Only HTTP handlers write this value. Never access flash in the PWM task.
  if(nvsOK)saveRecord("manual34",mode);
  xSemaphoreTake(lockPwm,portMAX_DELAY);
  lastManual=mode;
  xSemaphoreGive(lockPwm);
}
void startRules(){
  uint32_t m=1;
  lastManual=loadRecord("manual34",m)&&m<=5?m:(scene.mode<=5?scene.mode:1);
  if(nvsOK)saveRecord("manual34",lastManual); // Seed once from the previous startup scene.
  setenv("TZ",ZONE_SL,1);tzset();
  Rules temp{};
  bool current=loadRecord("rules34",temp)&&temp.valid();
  if(current||(loadRecord("rules32",temp)&&temp.valid()))rules=temp;
  else{
    // Keep saved location, thresholds and timings. New fields start at defaults.
    struct Legacy31 { int32_t x[20]; } v31{};
    struct Legacy3 { int32_t x[19]; } v3{};
    static_assert(PLACE_ID==19 && SOUND_WINDOW==20,"Migration layout");
    Rules prior{};
    if(loadRecord("rules31",v31))memcpy(prior.x,v31.x,sizeof(v31.x));
    else if(loadRecord("rules3",v3))memcpy(prior.x,v3.x,sizeof(v3.x));
    if(prior.valid())rules=prior;
  }
  if(!current && rules.x[LIGHT_SCENE]==1)rules.x[LIGHT_SCENE]=LAST_MANUAL;
  savedRules=rules;
  micTaskAvailable=xTaskCreate(micWorker,"Level",6144,nullptr,1,nullptr)==pdPASS;
}
struct Scheduler {
  ClockPlan clock{};
  NightLight light{};
  uint32_t lastTime=0,rRev=0,scale=FX_UNIT;
  int boundaries=-1;
  bool wasEvening=false;
  uint32_t eveningMode=1;
  Rules previousRules{};
  bool test=false,manual=false,previousSleep=false,finishedSleep=false;
  bool inNight=false;
  // Called under lockPwm, so snapshots and transitions are atomic to the LED task.
  Scene compute(uint32_t now){
    const auto *v=rules.x;
    bool changed=rRev!=rulesRev;
    if(changed){
      // Changing only the next program must not interrupt a running evening.
      Rules sameSchedule=rules;
      sameSchedule.x[LIGHT_SCENE]=previousRules.x[LIGHT_SCENE];
      bool onlyProgram=rRev && !memcmp(&sameSchedule,&previousRules,sizeof(Rules));
      previousRules=rules;
      rRev=rulesRev;
      if(!onlyProgram){clock.today=-1;manual=false;finishedSleep=false;}
      else changed=false;
    }
    if(changed||now-lastTime>=500){
      clock.tick(time(nullptr),rules);lastTime=now;
    }
    if(clock.evening&&!wasEvening)
      eveningMode=v[LIGHT_SCENE]==LAST_MANUAL?lastManual:uint32_t(v[LIGHT_SCENE]);
    wasEvening=clock.evening;
    int edge=(clock.evening?1:0)|(clock.sleep?2:0)|(clock.minute<0?4:0);
    if(edge!=boundaries){
      manual=false;boundaries=edge;
      if(!clock.sleep && previousSleep && !changed)finishedSleep=true;
      if(clock.evening)finishedSleep=false;
    }
    if(userAction){manual=true;userAction=false;test=false;light=NightLight{};finishedSleep=false;}
    bool beginTest=testCmd==1;
    if(testCmd){test=beginTest;testCmd=0;light=NightLight{};}
    const bool needMic=clock.sleep&&!manual&&!test;
    sound.enable(needMic&&micTaskAvailable,changed);
    const bool event=sound.takeEvent(now);
    int mic=needMic&&!micTaskAvailable?2:int(sound.status),level=int(sound.level);
    bool armed=needMic&&mic==1;
    previousSleep=clock.sleep&&!manual&&(armed||previousSleep);
    if(!clock.sleep)previousSleep=false;
    if(!test && (!clock.sleep||manual))light=NightLight{};
    if(test||armed||light.phase)light.tick(now,beginTest||event,rules);
    if(test&&!light.phase)test=false;
    inNight=test||previousSleep||light.phase;
    scale=FX_UNIT;
    Scene effect=scene;
    if(inNight){
      effect.mode=v[NIGHT_STYLE]?0:2;
      effect.brightness=100;
      scale=uint32_t(lroundf(light.level*float(FX_UNIT)*v[NIGHT_MAX]/100.0f));
    }else if(!manual){
      if(v[EVE])effect.mode=clock.evening?eveningMode:6;
      else if(finishedSleep)effect.mode=6;
    }
    if(effect.mode!=5 && scene.mode==5)effect.speed=100;
    if(effect.mode==5 && scene.mode!=5)effect.speed=30;
    live={clock.minute,clock.current.sunset,clock.current.start,clock.current.season,mic,level,
      test?5:light.phase?light.phase:armed?1:0,int(effect.mode),clock.evening,manual&&bool(v[EVE]||v[CHILD]),sound.window.count};
    return effect;
  }
};
Scheduler scheduler;
void timeSource(){
  static bool started=false;
  if(!started&&WiFi.status()==WL_CONNECTED){
    configTzTime(ZONE_SL,"pool.ntp.org","time.cloudflare.com");
    started=true;
  }
}
