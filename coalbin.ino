#include "global.h"
#include "dir.h"
#include "settings.h"
#include <jled_base.h>
#include <jled.h>
#include "webserver.h"
#include "config.h"
#include "wifi.h"
#include "pushbutton.h"
#include "screwfeeder.h"
#include "settings.h"
#include "database.h"
#include "timesync.h"
#include "sensors.h"
#include "dataprocessing.h"
#include <SPI.h>
#include <FS.h>
#include "binled.h"
#include "system.h"
#include "mqtt.h"
#include "eventlog.h"
#include "weatherunderground.h"

PushButton g_fullBinBtn;
ScrewFeeder g_feeder;
void led();
jled::JLed boardLed = JLed(LED_BUILTIN).Breathe(2000).DelayAfter(1000).Forever();


void setup()
{
  binled::mode(binled::ledMode::on);
  pinMode(LED_BINBTN,OUTPUT);
  Serial.begin(115200);
  fs::SPIFFSConfig cfg;
  cfg.setAutoFormat(FORMAT_SPIFFS_IF_FAILED);
  SPIFFS.setConfig(cfg);

  if (!SPIFFS.begin()) {
      Serial.println(F("Failed to mount file system."));
      cbinsystem::restart(F("Failed to mount file system."));
      return;
  }
  config::setup();
  config::readFile();
  timesync::TimeManager::setup();
  eventLog::setup();
  Database::setup();
  
  LOG_INFO(F("Started"));
  g_fullBinBtn.interval(30);
  g_fullBinBtn.attach(BINBTN,INPUT_PULLUP);
  if (g_fullBinBtn.read()==HIGH) {
    binled::mode(binled::ledMode::forgetWiFi);
    for(int start=millis(),now=millis();now-start<5000;now=millis()) {
      binled::update();
      if (g_fullBinBtn.update()) {
        if (g_fullBinBtn.read()==LOW) break;
      }
    }
    
    if (g_fullBinBtn.read()==HIGH) { //pushed down for more than 5s when powr-on results into WiFi reset
        LOG_INFO(F("Setup - longpress - Forget WiFi"));
        binled::mode(binled::ledMode::off);
        WifiHelper::forgetWiFi();
        cbinsystem::restart(F("Forget WiFi request triggered with Coalbin button longpress on startup"));
    }
  }
  delay(100);
  binled::mode(binled::ledMode::off);
  if (!WifiHelper::setup()) {
    cbinsystem::restart("WiFi helper setup failed");
  };
  timesync::TimeManager::syncFromNtp(true); //Force NTP sync
  dataprocessing::setup();
  webserver::setup();
  sensors::setup();
  #ifdef ENABLE_WEATHERUNDERGROUND
    weatherUnderground::setup();
  #endif
  mqtt::setup();
  #ifdef LISTDIR
    dir::setup();
  #endif
  g_fullBinBtn.interval(30);
  g_fullBinBtn.attach(BINBTN,INPUT_PULLUP);
  g_feeder.interval(100);
  g_feeder.attach(FEEDER,INPUT);
  led();
}

unsigned long lastShow;
void led() {
  if (dataprocessing::actualBinPerc()<=10) {
          binled::mode(binled::ledMode::emptyBin);
  }
  else {
    binled::mode(binled::ledMode::live);
  }
}

void loop()
{
  WifiHelper::update();
  
  binled::update();
  boardLed.Update();    
  timesync::TimeManager::update();
  Database::update();
  eventLog::update();
  switch(g_fullBinBtn.update()) {
      case PushButton::press::shortpress:
        break;
      case PushButton::press::longpress:
        LOG_DEBUG(F("longpress"));
        binled::mode(binled::ledMode::on);
        dataprocessing::fillup();
        break;

      case PushButton::press::down:
          binled::mode(binled::ledMode::off);
        break;
      
      case PushButton::press::up: 
        led();
        break;
      case PushButton::press::none:
        break;
  }
  
    
    if (g_feeder.update()) {
        g_feeder.setTimeOfLastFeed(timesync::TimeManager::now());
        g_feeder.totalRunDurationAdd(g_feeder.lastRunDuration());
        LOG_DEBUG(String(F("feeder duration "))+String(g_feeder.lastRunDuration()));
        led();  
   }
   
   webserver::update();
   sensors::update();
   #ifdef ENABLE_WEATHERUNDERGROUND
    weatherUnderground::update();
   #endif
   dataprocessing::update();
   mqtt::update();
}