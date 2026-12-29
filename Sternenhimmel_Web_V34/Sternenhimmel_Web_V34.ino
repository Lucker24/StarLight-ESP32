// StarLight • XIAO ESP32-C3 + PCA9685 SIG0..15, common anode
// D4/SDA GPIO6, D5/SCL GPIO7. USB CDC 115200. Keep Core Debug Level = None.
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include "Scenes.h"
#include "Treiber.h"
#include "Ansicht.h"
#include "Controller.h"
#include "NetworkSetup.h"
#include "ControlApi.h"

void setup(){
  Serial.begin(115200);
  pinMode(9, INPUT_PULLUP);
  startController();
  startNetwork();
  startApi();
}

void loop(){
  runNetwork();
  timeSource();
  runApi();
  delay(1);
}
