#pragma once
#include "eventlog.h"

//#define _DEBUG //log debug info
#define HOSTNAME "COALBIN-" //hostname for captive portal
#define WEBSERVER_PORT 80
#define IS_BASIC_AUTH false
#define BUILD_TIMEZONE -1 //timezone for build (calculates the smallest time)
#define ENABLE_DS1820_SENSORS //dallas available
#define ENABLE_OTA //OTA allowed
#define ENABLE_NTP_CLIENT //NTP client allowed
#define ENABLE_RTC //RTC board available
#define ENABLE_MQTT //RTC board available
#define ENABLE_DHT_SENSOR //DHT sensor available
#define ENABLE_WEATHERUNDERGROUND //Allow WU
#define OTA_Password "hWk35s8s-ne**lov&ny##Xk_g|Fn"
#define DHTTYPE DHT11 //version of DHT thermometter
#define ONE_WIRE_MAX_DEVICE 2 //max count. of Dallas thermometters
#define ENABLE_BINLED //Bin button LED enabled
//Pins definition
#define ONE_WIRE_BUS D3
#define DHTPIN D5
#define FEEDER D6
#define BINBTN D7
#define LED_BINBTN D8
#define CSV_SEPARATOR_COL ";"
#define CSV_SEPARATOR_ROW "\r\n"
#define HTML_FOLDER "html"
#define DIR_SEPARATOR "/"

#define FORMAT_SPIFFS_IF_FAILED true //format internal SD cart if it's necessairy
//#define LISTDIR //show dir listing to the serial console during start

//for DallasTemperature.h
#define TEMPERATURE_PRECISION 9 //dallas bit precission
#define REQUIRESALARMS false

//log forwarding
#define LOG_INFO(logStr)  eventLog::log(logStr,eventLog::logLevel::info);
#define LOG_WARN(logStr)  eventLog::log(logStr,eventLog::logLevel::warning);
#define LOG_ERR(logStr)  eventLog::log(logStr,eventLog::logLevel::error);

#ifdef _DEBUG
    #define LOG_DEBUG(logStr)  eventLog::log(logStr,eventLog::logLevel::debug);
#else
    #define LOG_DEBUG(logStr)  
#endif
/*
#define __LOG_FN(logStr) Serial.print(" *Log: ");Serial.println(logStr);
#define LOG_INFO(logStr) __LOG_FN(logStr)
#define LOG_WARN(logStr)  __LOG_FN(logStr)
#define LOG_DEBUG(logStr) __LOG_FN(logStr)
*/