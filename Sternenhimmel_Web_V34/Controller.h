#pragma once
Preferences prefs;
bool nvsOK=false, pwmOK=false, pwmUnknown=false, retryPwm=false;
bool readyPwm=false;
SemaphoreHandle_t lockPwm;
Einstellung laufend[AUSGAENGE], gespeichert[AUSGAENGE];
uint32_t revision[AUSGAENGE]{}, sceneRev=1, cycles[AUSGAENGE]{};
bool fire[AUSGAENGE]{};
uint16_t outPWM[AUSGAENGE]{};
Kanal motor[AUSGAENGE];
SelectedSky sky;
bool compareRequest=false,comparing=false;
Scene scene{1,34,100,16,30}, savedScene{};
bool demo=false;
uint32_t demoStart=0;

bool validScene(const Scene &s) {
  return s.mode<=6 && s.brightness<=100 && imBereich(s.count,1,16) &&
    imBereich(s.pulse,1,100) && (s.mode==5 ? imBereich(s.speed,5,120) : imBereich(s.speed,25,200));
}
bool sameScene(const Scene &a,const Scene &b) {
  return a.mode==b.mode && a.brightness==b.brightness && a.speed==b.speed &&
    a.pulse==b.pulse; // count is a legacy NVS slot, not a setting
}
String ledKey(unsigned i) {return "led"+String(i);}
template<typename T> bool loadRecord(const String &key,T &item) {
  return nvsOK && prefs.getBytesLength(key.c_str())==sizeof(item) &&
    prefs.getBytes(key.c_str(),&item,sizeof(item))==sizeof(item);
}
template<typename T> bool saveRecord(const String &key,const T &item) {
  if(!nvsOK) return false;
  T test{};
  if(loadRecord(key,test)&&memcmp(&test,&item,sizeof(item))==0)return true;
  return prefs.putBytes(key.c_str(),&item,sizeof(item))==sizeof(item) &&
    loadRecord(key,test) && memcmp(&test,&item,sizeof(item))==0;
}
#include "Scheduler.h"
void loadLights() {
  // Retain every V1 channel. A fresh controller starts in Natural.
  nvsOK=prefs.begin("sterne1",false);
  bool previous=nvsOK && prefs.isKey("apkey");
  for(unsigned i=0;i<AUSGAENGE;i++) {
    Einstellung p=standardwerte[0]; p.v[EIN]=(i==0);
    Einstellung tmp{};
    if(loadRecord(ledKey(i),tmp)&&gueltig(tmp)){p=tmp;previous=true;}
    laufend[i]=gespeichert[i]=p; revision[i]=1;
  }
  Scene tmp{};
  if(loadRecord("scene2",tmp)&&validScene(tmp))scene=tmp;
  else if(previous)scene.mode=0;
  scene.count=AUSGAENGE; // ignore old contiguous limits, retain the NVS record layout
  savedScene=scene;
}
void setScene(const Scene &s) {
  xSemaphoreTake(lockPwm,portMAX_DELAY);
  scene=s; ++sceneRev;userAction=true;
  xSemaphoreGive(lockPwm);
}
void setCustom(unsigned i,const Einstellung &e,bool playProfile=true) {
  xSemaphoreTake(lockPwm,portMAX_DELAY);
  userAction=true;
  if(laufend[i].v[EIN]!=e.v[EIN])++sceneRev;
  if(!gleich(e,laufend[i])){laufend[i]=e;++revision[i];fire[i]=false;}
  if(playProfile && scene.mode!=0){if(scene.mode==5)scene.speed=100;scene.mode=0;++sceneRev;}
  xSemaphoreGive(lockPwm);
}
void trigger(unsigned i) {
  xSemaphoreTake(lockPwm,portMAX_DELAY);fire[i]=true;xSemaphoreGive(lockPwm);
}
uint32_t cycle0() {
  xSemaphoreTake(lockPwm,portMAX_DELAY);uint32_t z=cycles[0];xSemaphoreGive(lockPwm);return z;
}
void outputTask(void *) {
  uint32_t seen[AUSGAENGE]{}, seenScene=0, last=0;
  uint16_t desired[AUSGAENGE]{}, actual[AUSGAENGE]{};
  Scene active{};
  bool init=true, ok=false,compare=false;
  uint32_t compareStart=0;
  for(;;) {
    if(init) {
      ok=preparePCA();
      for(unsigned i=0;i<AUSGAENGE;i++){motor[i]=Kanal{};seen[i]=0;actual[i]=0;}
      seenScene=0;sky=SelectedSky{};compare=false;
      xSemaphoreTake(lockPwm,portMAX_DELAY);
      pwmOK=ok;readyPwm=true;pwmUnknown=!ok;retryPwm=false;comparing=compareRequest=false;
      xSemaphoreGive(lockPwm);
      init=false;
      Serial.println(ok?"PCA9685 ready.":stateText);
    }
    uint32_t now=millis();
    if(ok && now-last>=FRAME_MS) {
      last=now;
      xSemaphoreTake(lockPwm,portMAX_DELAY);
      // Explicit serial T test only. No profile, scene, or NVS changes.
      if(userAction){compareRequest=false;compare=false;}
      if(compareRequest){compareStart=now;compare=true;compareRequest=false;}
      if(compare && now-compareStart>=5000U)compare=false;
      comparing=compare;
      Scene effect=scheduler.compute(now);
      const uint16_t selected=selectedMask(laufend);
      if(seenScene!=sceneRev||!sameScene(active,effect)||selected!=sky.mask){
        if(!seenScene || (active.mode && !effect.mode))memset(seen,0,sizeof(seen));
        seenScene=sceneRev;active=effect;sky.start(active,now,selected);
      }
      if(!active.mode)for(unsigned i=0;i<AUSGAENGE;i++) {
        if(seen[i]!=revision[i]){
          motor[i].ausgabe=scheduler.inNight?0:actual[i];motor[i].setzen(laufend[i],now);seen[i]=revision[i];
        }
        if(fire[i]){motor[i].vorgemerkt=true;fire[i]=false;}
      }
      xSemaphoreGive(lockPwm);
      if(active.mode)sky.frame(now,desired);
      for(unsigned i=0;i<AUSGAENGE;i++){
        if(!active.mode)desired[i]=motor[i].soll(now);
        const uint16_t hw=compare?(i<2?4095:0):
            (uint32_t(desired[i])*scheduler.scale+FX_UNIT/2)/FX_UNIT;
        if((hw!=actual[i] || (!active.mode&&motor[i].fertig)) && !setPWM(i,hw)){
          ok=false;
          bool off=allOff();
          xSemaphoreTake(lockPwm,portMAX_DELAY);pwmOK=false;pwmUnknown=!off;comparing=false;xSemaphoreGive(lockPwm);
          Serial.println(off?"I2C error. All off.":"I2C error. Outputs unconfirmed.");break;
        }
        actual[i]=hw;
        if(!active.mode)motor[i].bestaetigt(now,desired[i]);
      }
      xSemaphoreTake(lockPwm,portMAX_DELAY);
      for(unsigned i=0;i<AUSGAENGE;i++){outPWM[i]=ok?actual[i]:0;cycles[i]=motor[i].zaehler;}
      xSemaphoreGive(lockPwm);
    }
    if(!ok){
      xSemaphoreTake(lockPwm,portMAX_DELAY);
      init=retryPwm;sound.enable(false);live.mic=live.level=live.loudTicks=0;
      xSemaphoreGive(lockPwm);
    }
    vTaskDelay(pdMS_TO_TICKS(ok?1:50));
  }
}
void startController(){
  lockPwm=xSemaphoreCreateMutex();
  if(!lockPwm){Serial.println("Mutex error");while(true)delay(1000);}
  loadLights();
  startRules();
  busOK=Wire.begin(6,7,400000);
  if(busOK)Wire.setTimeOut(50);
  if(xTaskCreate(outputTask,"PWM",8192,nullptr,2,nullptr)!=pdPASS){
    readyPwm=true;pwmUnknown=true;Serial.println("PWM task error");
  }
}
