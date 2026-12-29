#pragma once
#include <time.h>
#include <sys/time.h>

// Local CET/CEST for Germany, Austria and Switzerland. Never send the entered coordinates to a web service.
constexpr char ZONE_SL[]="CET-1CEST,M3.5.0/2,M10.5.0/3";
enum AutoField { EVE, LAT4, LON4, LATEST, LIGHT_END, LIGHT_SCENE, CHILD, BED, WAKE, MIC_ON, THRESH, WAIT_MODE, RISE_SEC, HOLD_SEC, FALL_SEC, NIGHT_MAX, NIGHT_STYLE, LOC_SET, SEASON_ONLY, PLACE_ID, SOUND_WINDOW, RULE_LEN };
constexpr int LAST_MANUAL=6; // Only in LIGHT_SCENE. Scene mode 6 itself means Off.
struct Rules {
  int32_t x[RULE_LEN]={0,0,0,1200,1380,LAST_MANUAL, 0,1200,420,0,50,1, 90,120,180,4,0,0,0,0,15};
  bool valid()const{
    const int32_t lo[]={0,-899000,-1800000,0,0,0, 0,0,0,0,1,0,10,5,10,1,0,0,0,0,15};
    const int32_t hi[]={1,899000,1800000,1439,1439,LAST_MANUAL,1,1439,1439,1,90,2,600,3600,1200,100,1,1,4,399999,60};
    for(int i=0;i<RULE_LEN;i++)if(x[i]<lo[i]||x[i]>hi[i])return false;
    if(x[PLACE_ID] && (!x[LOC_SET] || x[PLACE_ID]<100000))return false;
    return x[BED]!=x[WAKE]&&x[LATEST]!=x[LIGHT_END];
  }
};
inline bool inWindow(int minute,int from,int until){
  return minute>=0 && from!=until && (from<until?(minute>=from&&minute<until):(minute>=from||minute<until));
}
struct DayPlan{int sunset=-1,start=-1,season=0;};
// NOAA solar equations, 90.833 degrees zenith. Date indices are zero-based.
inline int sundown(int yday,int year,int lat4,int lon4,int offset){
  const double rad=0.017453292519943295;
  const double lat=lat4*0.0001*rad;
  bool leap=year%4==0 && (year%100!=0 || year%400==0);
  double ut=1080-4*lon4*0.0001;
  for(int j=0;j<2;j++){
    double g=360*rad/(leap?366:365)*(yday+ut/1440.0-0.5);
    double eq=229.18*(0.000075+0.001868*cos(g)-0.032077*sin(g)-0.014615*cos(2*g)-0.040849*sin(2*g));
    double dec=0.006918-0.399912*cos(g)+0.070257*sin(g)-0.006758*cos(2*g)+0.000907*sin(2*g)-0.002697*cos(3*g)+0.00148*sin(3*g);
    double u=(cos(90.833*rad)-sin(lat)*sin(dec))/(cos(lat)*cos(dec));
    if(u< -1.0||u>1.0)return -1;
    ut=720-4*(lon4*0.0001-acos(u)/rad)-eq;
  }
  return (int(lround(ut))+offset+2880)%1440;
}
inline DayPlan dayPlan(tm d,const Rules &r){
  d.tm_hour=12;d.tm_min=d.tm_sec=0;d.tm_isdst=-1;
  mktime(&d);
  DayPlan p;
  const auto *v=r.x;
  int m=d.tm_mon+1;
  p.season=m>=3&&m<=5?1:m>=6&&m<=8?2:m>=9&&m<=11?3:4;
  if(v[LOC_SET] && v[LAT4]<0)p.season=(p.season+1)%4+1;
  if(v[LOC_SET])p.sunset=sundown(d.tm_yday,d.tm_year+1900,v[LAT4],v[LON4],d.tm_isdst>0?120:60);
  if(!v[SEASON_ONLY]||v[SEASON_ONLY]==p.season)
    p.start=p.sunset<0||p.sunset>v[LATEST]?v[LATEST]:p.sunset;
  return p;
}
struct ClockPlan{
  int today=-1,minute=-1;
  DayPlan current{},previous{};
  bool evening=false,sleep=false;
  void tick(time_t stamp,const Rules &r){
    const auto *v=r.x;
    if(stamp<1704067200){minute=today=-1;current=previous=DayPlan{};sleep=evening=false;return;}
    tm local{};localtime_r(&stamp,&local);
    int tag=local.tm_year*400+local.tm_yday;
    if(today!=tag){
      today=tag;current=dayPlan(local,r);
      local.tm_mday--;previous=dayPlan(local,r);
    }
    minute=local.tm_hour*60+local.tm_min;
    int a=current.start,b=previous.start,end=v[LIGHT_END];
    bool after=a>=0 && minute>=a && (a>end||minute<end);
    bool tail=b>end && minute<end;
    evening=v[EVE]&&(after||tail);
    sleep=v[CHILD]&&v[MIC_ON]&&inWindow(minute,v[BED],v[WAKE]);
  }
};
// One flag per 100 ms of sound. Silence ages entries, but never refreshes the light.
struct SoundWindow {
  uint8_t history[600]{};
  unsigned head=0,count=0,capacity=0;
  constexpr void reset(){head=count=capacity=0;}
  constexpr bool add(bool loud,unsigned windowSec,unsigned mode){
    const unsigned size=windowSec*10U;
    if(size<150 || size>600 || mode>2){reset();return false;}
    if(size!=capacity){
      head=count=0;capacity=size;
      for(unsigned j=0;j<size;++j)history[j]=0;
    }
    count-=history[head];history[head]=loud?1:0;count+=history[head];
    if(++head==capacity)head=0;
    const unsigned goal=mode==2?100U:mode==1?30U:1U;
    return loud && count>=goal;
  }
};
struct NightLight{
  uint32_t edge=0,lastSound=0;
  int phase=0;
  float initial=0,level=0;
  static float ease(float x){return x*x*(3-2*x);}
  void tick(uint32_t now,bool event,const Rules &r){
    if(event){
      lastSound=now;
      if(phase==0||phase==4){initial=level;edge=now;phase=2;}
    }
    if(phase==2){
      uint32_t dt=now-edge,dur=r.x[RISE_SEC]*1000U;
      if(dt>=dur){phase=3;level=1;lastSound=now;}
      else level=initial+(1-initial)*ease(float(dt)/dur);
    }else if(phase==3 && now-lastSound>=r.x[HOLD_SEC]*1000U){
      phase=4;edge=now;
    }else if(phase==4){
      uint32_t dt=now-edge,dur=r.x[FALL_SEC]*1000U;
      if(dt>=dur){phase=0;level=0;}
      else level=1-ease(float(dt)/dur);
    }
  }
};
