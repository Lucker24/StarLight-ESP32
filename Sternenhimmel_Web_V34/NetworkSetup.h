#pragma once
constexpr char HOSTNAME_SL[]="starlight";
constexpr char SETUP_SSID[]="StarLight-Setup";
constexpr char SETUP_KEY[]="StarLight123";
constexpr uint8_t BOOT_PIN_SL=9;
struct WifiEntry { char ssid[33]; char key[64]; };
WifiEntry home{}, candidate{};
bool hasHome=false, portal=false, dnsOK=false, mdnsOK=false;
bool scanBusy=false;
uint32_t scanTime=0,netTimer=0,portalSince=0,mdnsTime=0;
String networks="[]";
DNSServer dnsServer;
enum LinkState {SETUP_READY, JOIN_PENDING, JOINING, JOIN_OK, BAD_KEY_OR_NETWORK, STORE_FAILED, RECONNECT, LINKED};
LinkState linkState=SETUP_READY;
bool gotNetwork(){
  return WiFi.status()==WL_CONNECTED && uint32_t(WiFi.localIP())!=0;
}
bool validWifi(const WifiEntry &w){
  size_t n=strnlen(w.ssid,sizeof(w.ssid)),p=strnlen(w.key,sizeof(w.key));
  return n>=1 && n<=32 && p>=8 && p<=63 && strcmp(w.ssid,SETUP_SSID)!=0;
}
void startMdns(){
  if(mdnsOK)MDNS.end();
  mdnsOK=MDNS.begin(HOSTNAME_SL);
  if(mdnsOK)MDNS.addService("http","tcp",80);
  mdnsTime=millis();
}
void stopPortal(){
  if(dnsOK){dnsServer.stop();dnsOK=false;}
  if(portal){
    if(!WiFi.mode(WIFI_STA)||WiFi.getMode()!=WIFI_STA){ESP.restart();return;}
    WiFi.scanDelete();
    portal=false;
  }
  networks="[]";
  scanBusy=false;
}
void openPortal(){
  if(portal)return;
  WiFi.mode(WIFI_AP_STA);
  WiFi.disconnect(false,true);
  portal=WiFi.softAP(SETUP_SSID,SETUP_KEY,6,0,4);
  portalSince=millis();linkState=SETUP_READY;
  if(portal){
    dnsServer.setTTL(5);
    dnsOK=dnsServer.start(53,"*",WiFi.softAPIP());
    Serial.println("Setup Wi-Fi ready. http://starlight.test/");
  } else Serial.println("Access point failed.");
  startMdns();
}
void connectSaved(){
  stopPortal();
  WiFi.mode(WIFI_STA);
  WiFi.begin(home.ssid,home.key);
  linkState=RECONNECT;netTimer=millis();
}
void startNetwork(){
  hasHome=loadRecord("home2",home)&&validWifi(home);
  WiFi.persistent(false);
  WiFi.setHostname(HOSTNAME_SL);
  WiFi.setAutoReconnect(false);
  if(hasHome)connectSaved();else openPortal();
}
String jsonName(const String &name) {
  String out="\"";
  for(size_t i=0;i<name.length();i++){
    unsigned char c=name[i];
    if(c<32 || c==127)return String();
    if(c=='"' || c=='\\')out+='\\';
    out+=char(c);
  }
  return out+"\"";
}
bool beginScan(){
  if(!portal||scanBusy||linkState==JOINING||linkState==JOIN_PENDING||linkState==JOIN_OK)return false;
  WiFi.scanDelete();
  int n=WiFi.scanNetworks(true,false,false,175);
  if(n==WIFI_SCAN_FAILED)return false;
  scanTime=millis();scanBusy=true;networks="[]";return true;
}
void checkScan(){
  if(!scanBusy)return;
  int n=WiFi.scanComplete();
  if(n==WIFI_SCAN_RUNNING && millis()-scanTime<11000)return;
  networks="[";
  int used=0;
  for(int i=0;i<n&&i<255&&used<24;i++){
    String name=WiFi.SSID(i);
    if(!name.length()||name==SETUP_SSID)continue;
    String item=jsonName(name);
    if(!item.length() || networks.indexOf(item)>=0)continue;
    if(used++)networks+=',';
    networks+=item;
  }
  networks+="]";WiFi.scanDelete();scanBusy=false;
}
void bootKey(){
  static bool raw=false,stable=false,armed=false;
  static uint32_t edge=0,down=0,sampled=0,lastLow=0;
  uint32_t now=millis();bool pressed=digitalRead(BOOT_PIN_SL)==LOW;
  if(now-sampled>500){armed=false;stable=false;edge=now;}
  sampled=now;
  if(pressed)lastLow=now;
  if(pressed!=raw){edge=now;raw=pressed;}
  if(now-edge<50)return;
  if(!armed){if(!pressed && now>=1500)armed=true;return;}
  if(pressed==stable)return;
  stable=pressed;
  if(pressed){down=now;return;}
  uint32_t dt=lastLow-down;
  if(dt>=10000){
    // No reset on power-up. Only StarLight's namespace is cleared.
    if(nvsOK && prefs.clear()){
      WiFi.disconnect(false,true);Serial.println("StarLight factory reset.");delay(150);ESP.restart();
    } else Serial.println("Reset failed. Storage unavailable.");
  } else if(dt>=3000){
    if(portal)portalSince=millis();else openPortal();
  }
}
void runNetwork(){
  bootKey();checkScan();
  uint32_t now=millis();
  if(!mdnsOK && (portal||gotNetwork()) && now-mdnsTime>=30000)startMdns();
  if(portal) {
    if(linkState==JOIN_PENDING && now-netTimer>=1000){
      WiFi.disconnect(false,true);
      WiFi.begin(candidate.ssid,candidate.key);
      linkState=JOINING;netTimer=millis();
    } else if(linkState==JOINING){
      if(gotNetwork() && WiFi.SSID()==candidate.ssid){
        if(saveRecord("home2",candidate)){
          home=candidate;hasHome=true;linkState=JOIN_OK;netTimer=now;
        }else{linkState=STORE_FAILED;WiFi.disconnect(false,true);}
        candidate=WifiEntry{};
      }else if(now-netTimer>=28000){
        WiFi.disconnect(false,true);
        candidate=WifiEntry{};linkState=BAD_KEY_OR_NETWORK;
      }
    } else if(linkState==JOIN_OK && now-netTimer>=4000){
      stopPortal();linkState=LINKED;startMdns();
      Serial.println("Home Wi-Fi connected. Setup closed. http://starlight.local/");
    } else if(hasHome && !scanBusy && linkState!=JOINING && linkState!=JOIN_PENDING && linkState!=JOIN_OK && now-portalSince>=600000){
      connectSaved();
    }
  } else if(hasHome){
    if(gotNetwork()){
      if(linkState!=LINKED){linkState=LINKED;startMdns();Serial.println("Home Wi-Fi ready.");}
    }else if(linkState!=RECONNECT||now-netTimer>30000){
      connectSaved();
    }
  } else if(now-portalSince>=15000)openPortal();
}
