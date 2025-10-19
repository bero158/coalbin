#include "settings.h"
#include <ArduinoJson.h>
#include <ESP8266WiFi.h>
#include "TimeLib.h"
#include "config.h"
#include "weatherunderground.h"
#include "cputimer.h"
#include <ESP8266HTTPClient.h>
#define CALC_AVG
#ifdef CALC_AVG
    #include "average.h"
#endif
namespace weatherUnderground {
    wuData wu;
    String _nearestStation;
    String buildUrl();
    #ifdef CALC_AVG
        iAvg<float> outdoorTempAvg;
    #endif
    // HTTP request
    cpuTimer lastRequest;
    cpuTimer lastNSLook(3*SECS_PER_HOUR*1000);
    bool readWuJson(Stream *json);
    
    bool findNearestStation();
    String nearestStation() {
        return _nearestStation;
    }
    void setup() {
        LOG_DEBUG("WU setup start");
        findNearestStation();
        LOG_DEBUG("WU setup end");
    }
    float resetOutdoorAvgTemp() {
        #ifdef CALC_AVG
        return outdoorTempAvg.reset();
        #else
        return 0;
        #endif
    }
    bool update() {
        bool ret=false;
        if (lastRequest.isOverTimeS(10*SECS_PER_MIN)) {
            if (WiFi.status() != WL_CONNECTED) return false;
            findNearestStation();
            String url=buildUrl();
            if (url==emptyString) return false;
            WiFiClient client;
            HTTPClient http;
            http.setTimeout(1000);
            if (http.begin(client,url)) {
                int httpCode = http.GET();
                if (httpCode == 200) {
                    ret=readWuJson(http.getStreamPtr());
                }
                http.end();
            }
        } 
        #ifdef CALC_AVG
            if (ret) outdoorTempAvg.add(wu.temp);
        #endif
        
        return ret; 
    }
    String urlTail() {
            String apiKey=config::getValue(config::eSetType::wuApiKey);
            if (apiKey==emptyString) return emptyString;
            String request =String(F("&apiKey="))+apiKey+String(F("&format=json"));
            return request;
    }
    
    String station() {
        String stationID=config::getValue(config::eSetType::wuStationID);//user set the code directly
        if (stationID==emptyString) stationID=_nearestStation; //fetched from geocode
        return stationID;
    }
   
   String buildUrl() {
       String stationID=station();
        if (stationID==emptyString) return emptyString;//we haven't found any station
        String units=(getValue(config::eSetType::unitss)=="metric")? "m":"e";
        String url=WUNDERGROUND + String(F("/v2/pws/observations/current?numericPrecision=decimal&units="))+units+String(F("&stationId="))+stationID+urlTail();
        return url;
   }
   
    bool readWuNearestJson(Stream *json)
    {
        //fills global value nearestStation
       // StaticJsonDocument<2048> jsonDoc;
        StaticJsonDocument<1024> jsonDoc;
        StaticJsonDocument<200> filter;
        filter["location"]["stationId"] = true;
        filter["location"]["qcStatus"] = true;

        // Parse JSON
        //DeserializationError error=deserializeJson(jsonDoc, json,jsonSize,DeserializationOption::NestingLimit(3));
        DeserializationError error=deserializeJson(jsonDoc, *json,DeserializationOption::Filter(filter));
        if (error) {
            LOG_DEBUG(String(F("deserializeJson() failed with code "))+error.c_str());
            return false;
        }
        // Extract weather info from parsed JSON
        JsonObject location = jsonDoc["location"];
        JsonArray stationStatus = location["qcStatus"];
        unsigned long workingSt = 0;
        int qcStatus = -1;
        for(JsonVariant v : stationStatus) {
            qcStatus= v.as<int>();
            if (qcStatus>0) break;
            workingSt++;
        }
        //in case everything failed, take 1st station (0)
        if (qcStatus<1) workingSt=0;
        _nearestStation=location["stationId"][workingSt].as<String>();
         LOG_INFO(_nearestStation);
        return (_nearestStation==emptyString)? false:true;
    }
    bool readWuJson(Stream *stream)
    {
        StaticJsonDocument<1024> jsonDoc;
        // Parse JSON
        DeserializationError error=deserializeJson(jsonDoc, *stream,DeserializationOption::NestingLimit(4));
        if (error) {
            LOG_DEBUG(String(F("deserializeJson() failed with code "))+error.c_str());
            return false;
        }
        // Extract weather info from parsed JSON
        JsonObject observation = jsonDoc["observations"][0];
        JsonObject units;
        if (getValue(config::eSetType::unitss)=="metric") {
            units=observation["metric"];
            }
        else {
            units=observation["imperial"];
            }
        wu.temp = units["temp"];
        wu.humi = observation["humidity"];
        wu.pressure = units["pressure"];
    //  wu.observation_time = observation["obsTimeLocal"].as<const char *>();
        return true;
    }

    bool findNearestStation() {
        bool ret=false;
        if (lastNSLook.isOverTime()) {
            //https://api.weather.com/v3/location/near?geocode=50.34279,14.705099&product=pws&format=json&apiKey=xxxxxx
            //WiFiClient httpclient;
            if (WiFi.status() != WL_CONNECTED) return false;
            String geocode=config::getValue(config::eSetType::geocode);
            String url=WUNDERGROUND + String(F("/v3/location/near?product=pws&geocode="))+geocode+urlTail();
            if (url==emptyString) return false;
            WiFiClient client;
            HTTPClient http;
            http.setTimeout(1000);
            if (http.begin(client,url)) {
                int httpCode = http.GET();
                if (httpCode == 200) {
                    ret=readWuNearestJson(http.getStreamPtr());
                }
                http.end();
            }
        }
        return ret;
    }
}