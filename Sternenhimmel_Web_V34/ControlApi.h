#pragma once
class StarServer:public WebServer{
 public:
  StarServer():WebServer(80){}
  bool ready(){return bool(_server);}
};
StarServer web;
uint32_t visits=0,reads=0,actions=0;

bool apRequest(){return portal && web.client().localIP()==WiFi.softAPIP();}
bool allowHost(){
  String h=web.hostHeader();h.toLowerCase();
  if(h.endsWith(":80"))h.remove(h.length()-3);
  if(h.endsWith("."))h.remove(h.length()-1);
  return h=="starlight.local"||h=="starlight"||h==web.client().localIP().toString()||
    (apRequest()&&h=="starlight.test");
}
void headers(){
  web.sendHeader("Cache-Control","no-store");
  web.sendHeader("X-Frame-Options","DENY");
  web.sendHeader("Referrer-Policy","no-referrer");
  web.sendHeader("X-Content-Type-Options","nosniff");
}
void errorReply(int status,const char* code){
  headers(); web.send(status,"text/plain; charset=utf-8",code);
}
bool validPost(){
  return allowHost() && web.header("X-StarLight")=="31";
}
bool number(const String &s,uint32_t &n){
  if(!s.length()||s.length()>9)return false;
  n=0;
  for(size_t j=0;j<s.length();j++){
    if(s[j]<'0'||s[j]>'9')return false;
    n=n*10+s[j]-'0';
  }
  return true;
}
bool vectorIn(const String &s,uint32_t *v,unsigned len){
  if(s.length()>180)return false;
  int p=0;
  for(unsigned f=0;f<len;f++){
    int q=s.indexOf(',',p);
    if((q<0)!=(f==len-1))return false;
    if(q<0)q=s.length();
    if(!number(s.substring(p,q),v[f]))return false;
    p=q+1;
  }
  return true;
}
String networkStatus(){
  String s="\"ap\":";s+=apRequest()?"true":"false";
  s+=",\"link\":";s+=unsigned(linkState);
  s+=",\"mdns\":";s+=mdnsOK?"true":"false";
  s+=",\"dns\":";s+=dnsOK?"true":"false";
  s+=",\"scan\":";s+=scanBusy?"true":"false";
  s+=",\"names\":";s+=apRequest()?networks:"[]";
  return s;
}
bool readRules(const String &text,Rules &r){
  int from=0;
  if(text.length()>190)return false;
  for(unsigned k=0;k<RULE_LEN;k++){
    int next=text.indexOf(',',from);
    if((next<0)!=(k==RULE_LEN-1))return false;
    if(next<0)next=text.length();
    String a=text.substring(from,next);
    bool negative=a.startsWith("-");
    uint32_t v;
    if(!number(a.substring(negative?1:0),v))return false;
    r.x[k]=negative?-int32_t(v):int32_t(v);
    from=next+1;
  }
  return r.valid();
}
void sendClock(){
  if(!validPost())return errorReply(403,"host");
  if(time(nullptr)<1704067200){
    String stamp=web.arg("stamp");
    if(stamp.length()!=10)return errorReply(422,"invalid");
    uint64_t sec=0;
    for(size_t j=0;j<stamp.length();j++){char c=stamp[j];if(c<'0'||c>'9')return errorReply(422,"invalid");sec=sec*10+c-'0';}
    if(sec<1704067200||sec>4102444799ULL)return errorReply(422,"invalid");
    timeval tv{};tv.tv_sec=time_t(sec);settimeofday(&tv,nullptr);
  }
  headers();web.send(200,"application/json","{}");
}
String readLive(){
  uint16_t duty[AUSGAENGE];
  xSemaphoreTake(lockPwm,portMAX_DELAY);
  LiveStatus l=live;bool ok=pwmOK,cmp=comparing;memcpy(duty,outPWM,sizeof(duty));
  xSemaphoreGive(lockPwm);
  char data[268];
  snprintf(data,sizeof(data),R"json({"clock":%d,"sunset":%d,"start":%d,"season":%d,"mic":%d,"level":%d,"night":%d,"actual":%d,"evening":%s,"manual":%s,"loudTicks":%u})json",l.clock,l.sunset,l.start,l.season,l.mic,l.level,l.night,l.actualMode,l.evening?"true":"false",l.manual?"true":"false",l.loudTicks);
  String result(data);result.remove(result.length()-1);
  result+=",\"compare\":";result+=cmp?"true":"false";
  result+=",\"pwm\":";
  if(!ok)result+="null";
  else{
    result+='[';
    for(unsigned i=0;i<AUSGAENGE;++i){if(i)result+=',';result+=duty[i];}
    result+=']';
  }
  result+='}';return result;
}
void statusJSON(){
  String s;s.reserve(3100);
  uint16_t pwm[16];bool ok,unknown;
  xSemaphoreTake(lockPwm,portMAX_DELAY);
  memcpy(pwm,outPWM,sizeof(pwm));ok=pwmOK;unknown=pwmUnknown;
  xSemaphoreGive(lockPwm);
  s="{\"ok\":";s+=ok?"true":"false";
  s+=",\"unsicher\":";s+=unknown?"true":"false";
  s+=",\"nvs\":";s+=nvsOK?"true":"false";
  s+=",\"demo\":";s+=demo?"true":"false";s+=',';s+=networkStatus();
  s+=",\"scene\":[";s+=scene.mode;s+=',';s+=scene.brightness;s+=',';s+=scene.speed;
  s+=',';s+=selectedCount(selectedMask(laufend));s+=',';s+=scene.pulse;s+="],\"sr\":";s+=sceneRev;
  s+=",\"temp\":";s+=(sameScene(scene,savedScene)&&selectedMask(laufend)==selectedMask(gespeichert))?"false":"true";
  s+=",\"lastManual\":";s+=lastManual;
  s+=",\"auto\":[";
  for(int j=0;j<RULE_LEN;j++){if(j)s+=',';s+=rules.x[j];}
  s+="],\"ar\":";s+=rulesRev;
  s+=",\"atmp\":";s+=memcmp(&rules,&savedRules,sizeof(rules))?"true":"false";
  s+=",\"live\":";s+=readLive();
  s+=",\"rows\":[";
  for(unsigned i=0;i<AUSGAENGE;i++){
    if(i)s+=',';
    s+='[';s+=revision[i];s+=',';s+=pwm[i];s+=',';s+=gleich(laufend[i],gespeichert[i])?'0':'1';
    for(auto x:laufend[i].v){s+=',';s+=x;}
    s+=']';
  }
  s+="]}";
  headers();web.send(200,"application/json",s);
}
void setLights(){
  if(!validPost())return errorReply(403,"host");
  uint32_t sr;
  if(!number(web.arg("sr"),sr)||sr!=sceneRev)return errorReply(409,"conflict");
  String op=web.arg("op");
  if(op=="auto"||op=="saveAuto"||op=="restoreAuto"||op=="nightTest"||op=="nightStop"){
    uint32_t rev;
    if(!number(web.arg("ar"),rev)||rev!=rulesRev)return errorReply(409,"conflict");
    if(op=="nightTest"||op=="nightStop"){
      xSemaphoreTake(lockPwm,portMAX_DELAY);
      testCmd=op=="nightTest"?1:-1;
      xSemaphoreGive(lockPwm);
    }else{
      Rules r=savedRules;
      if(op!="restoreAuto"&&!readRules(web.arg("p"),r))return errorReply(422,"invalid");
      if(op=="saveAuto"){
        if(!saveRecord("rules34",r))return errorReply(500,"store");
        savedRules=r;
      }
      xSemaphoreTake(lockPwm,portMAX_DELAY);
      if(op=="restoreAuto")testCmd=-1;
      if(memcmp(&rules,&r,sizeof(r)) || op=="restoreAuto"){rules=r;++rulesRev;}
      xSemaphoreGive(lockPwm);
    }
    delay(14);
  }else if(op=="preset"||op=="tryPreset"||op=="restorePreset"){
    Scene s=savedScene;
    if(op!="restorePreset"){
      uint32_t v[5];
      if(!vectorIn(web.arg("p"),v,5))return errorReply(422,"invalid");
      s=Scene{v[0],v[1],v[2],AUSGAENGE,v[4]};
      if(!validScene(s))return errorReply(422,"invalid");
    }
    if(op=="preset"){
      // Save enable flags without committing unrelated, temporary edits.
      for(unsigned j=0;j<AUSGAENGE;++j){
        if(gespeichert[j].v[EIN]==laufend[j].v[EIN])continue;
        Einstellung keep=gespeichert[j];keep.v[EIN]=laufend[j].v[EIN];
        if(!saveRecord(ledKey(j),keep))return errorReply(500,"store");
        gespeichert[j]=keep;
      }
      if(!saveRecord("scene2",s))return errorReply(500,"store");
      savedScene=s;
    }
    rememberManual(s.mode);
    demo=false;setScene(s);
  }else{
    uint32_t i,rev;
    if(!number(web.arg("id"),i)||i>=AUSGAENGE||!number(web.arg("rev"),rev))return errorReply(400,"invalid");
    if(rev!=revision[i])return errorReply(409,"conflict");
    if(op=="shoot"){
      if(scene.mode||laufend[i].v[ART]!=6||!laufend[i].v[EIN])return errorReply(400,"shoot");
      trigger(i);
    }else{
      // A toggle selects LEDs for the running scene without switching modes.
      bool playProfile=op=="apply" && web.arg("keep")!="1";
      Einstellung neu{};
      if(op=="restore")neu=gespeichert[i];
      else if((op!="save"&&op!="apply")||!vectorIn(web.arg("p"),neu.v,FELDER)||!gueltig(neu))return errorReply(422,"invalid");
      if(op=="save"){
        Scene s=scene.mode==0?scene:savedScene;
        uint32_t dirty=0;
        if(!number(web.arg("mask"),dirty)||dirty>65535)return errorReply(422,"invalid");
        for(unsigned j=0;j<AUSGAENGE;j++)if(j==i||(dirty&(1UL<<j))){
          Einstellung toSave=j==i?neu:laufend[j];
          if(!saveRecord(ledKey(j),toSave))return errorReply(500,"store");
          gespeichert[j]=toSave;
        }
        if(!saveRecord("scene2",s))return errorReply(500,"store");
        savedScene=s;
      }
      if(playProfile)rememberManual(0);
      demo=false;setCustom(i,neu,playProfile);
    }
  }
  ++actions;
  if(op=="tryPreset"||op=="apply"||op=="restore"||op=="restorePreset"||op=="preset"||op=="save")delay(14);
  statusJSON();
}
void netApi(){
  if(!allowHost())return errorReply(403,"host");
  if(web.method()==HTTP_POST){
    if(!apRequest()||!validPost())return errorReply(403,"physical");
    if(scanBusy || linkState==JOIN_PENDING||linkState==JOINING||linkState==JOIN_OK)return errorReply(409,"wait");
    String op=web.arg("op");
    if(op=="scan"){
      if(!beginScan())return errorReply(503,"noscan");
    }else if(op=="join"){
      if(!nvsOK)return errorReply(500,"store");
      String ssid=web.arg("ssid"),pw=web.arg("key");
      if(!ssid.length() || ssid.length()>32 || pw.length()<8 || pw.length()>63 ||
         strlen(ssid.c_str())!=ssid.length() || strlen(pw.c_str())!=pw.length())return errorReply(422,"wifi");
      WifiEntry entry{};
      ssid.toCharArray(entry.ssid,sizeof(entry.ssid));pw.toCharArray(entry.key,sizeof(entry.key));
      if(!validWifi(entry))return errorReply(422,"wifi");
      candidate=entry;
      linkState=JOIN_PENDING;netTimer=millis();networks="[]";
    }else return errorReply(400,"invalid");
  }
  headers();web.send(200,"application/json",String("{")+networkStatus()+"}");
}
void redirectPortal(){
  if(apRequest()&&web.method()==HTTP_GET){
    headers();web.sendHeader("Location",dnsOK?"http://starlight.test/#setup":"http://starlight.local/#setup",true);
    web.send(302,"text/plain","StarLight");
  }else errorReply(404,"StarLight");
}
#include "Ortsdaten.h"
void serveLocations(unsigned id){
  if(!allowHost())return errorReply(403,"host");
  headers(); web.sendHeader("Content-Encoding","gzip");
  web.send_P(200,"text/plain; charset=utf-8",directoryBlob[id],directorySize[id]);
}
void startApi(){
  static const char *names[]={"X-StarLight"};
  web.collectHeaders(names,1);
  web.on("/",HTTP_GET,[](){
    if(!allowHost())return redirectPortal();
    ++visits;headers();web.send_P(200,"text/html; charset=utf-8",SEITE,sizeof(SEITE)-1);
  });
  web.on("/places/DE.tsv",HTTP_GET,[](){serveLocations(0);});
  web.on("/places/AT.tsv",HTTP_GET,[](){serveLocations(1);});
  web.on("/places/CH.tsv",HTTP_GET,[](){serveLocations(2);});
  web.on("/api",HTTP_GET,[](){if(!allowHost())return errorReply(403,"host");++reads;statusJSON();});
  web.on("/set",HTTP_POST,setLights);
  web.on("/clock",HTTP_POST,sendClock);
  web.on("/live",HTTP_GET,[](){
    if(!allowHost())return errorReply(403,"host");
    headers();web.send(200,"application/json",readLive());
  });
  web.on("/wifi",HTTP_POST,netApi);web.on("/wifi",HTTP_GET,netApi);
  web.on("/favicon.ico",HTTP_GET,[](){web.send(204);});
  web.onNotFound(redirectPortal);
  web.begin();
}
void report(){
  xSemaphoreTake(lockPwm,portMAX_DELAY);
  bool ok=pwmOK,cmp=comparing;unsigned pwm=outPWM[0],pwm1=outPWM[1],z=cycles[0],lit=0;
  unsigned mask=selectedMask(laufend);
  for(auto p:outPWM)if(p)lit++;
  xSemaphoreGive(lockPwm);
  Serial.printf("StarLight 3.3 | AP %d | DNS %d | mDNS %d | Home %d | Clients %u\n",portal,dnsOK,mdnsOK,linkState==LINKED,portal?WiFi.softAPgetStationNum():0);
  Serial.println(readLive());
  Serial.printf("HTTP %d | Pages %u | Reads %u | Changes %u | NVS %d\n",web.ready(),unsigned(visits),unsigned(reads),unsigned(actions),nvsOK);
  Serial.printf("PWM %d | Scene %u | Active %u | Mask 0x%04X | SIG0 %u | SIG1 %u | Test %d | Cycles %u | Heap %u\n",ok,unsigned(scene.mode),lit,mask,pwm,pwm1,cmp,z,ESP.getFreeHeap());
  Serial.println("http://starlight.local/");
}
void singleLight(unsigned m){
  Einstellung e=standardwerte[m-1];
  if(demo&&m==6)e.v[MINPULSE]=e.v[MAXPULSE]=1;
  setCustom(0,e);demoStart=cycle0();
}
void runApi(){
  web.handleClient();
  static bool attached=false;
  if(!Serial)attached=false;
  if(Serial&&!attached){
    xSemaphoreTake(lockPwm,portMAX_DELAY);bool ready=readyPwm;xSemaphoreGive(lockPwm);
    if(ready){report();attached=true;}
  }
  if(Serial.available()){
    int c=Serial.read();
    if(c=='?'||c=='h'||c=='w')report();
    if(c=='T'){
      xSemaphoreTake(lockPwm,portMAX_DELAY);
      bool canTest=pwmOK && !userAction;
      if(canTest)compareRequest=true;
      xSemaphoreGive(lockPwm);
      if(canTest){
        delay(120);Serial.println("SIG0 + SIG1 test | 5 s | 4095 | other outputs off");report();
      }else Serial.println("PWM unavailable or busy. Check status with h.");
    }
    if(c=='d'){demo=true;singleLight(1);}
    if(c>='1'&&c<='6'){demo=false;singleLight(c-'0');}
    if(c=='s'&&!scene.mode&&laufend[0].v[ART]==6)trigger(0);
    if(c=='0'){demo=false;Einstellung e=laufend[0];e.v[EIN]=0;setCustom(0,e);}
    if(c=='x'){xSemaphoreTake(lockPwm,portMAX_DELAY);retryPwm=true;xSemaphoreGive(lockPwm);}
  }
  if(demo && cycle0()-demoStart>=2)singleLight(laufend[0].v[ART]%6+1);
}
