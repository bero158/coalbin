#include "settings.h"
#include "SPIFFSLogger.h"
#include "dir.h"
#include <stdlib.h>
#include <SPI.h>
#include <FS.h>
#include <string>
#include "config.h"
#include "xml.h"
#include "timesync.h"
#include "webserver.h"
#include "eventlog.h"
#include "csvutil.h"
#define DIR_LOGS "/logs"
#define MAX_LOGSTR 100
#define MAX_READ 10

namespace eventLog {
    struct logData {
        logLevel level;
        char text[MAX_LOGSTR];
    };
    SPIFFSLogger<logData> logLog(DIR_LOGS, 10);
    
    bool setup() {
        time_t now=timesync::TimeManager::now();
        logLog.init(now);
        update();
        return true;
    }
    void update() {
        time_t now=timesync::TimeManager::now();
        logLog.process(now);
    }
    
      
    void log(const String &logStr,logLevel level) {
        logData data;
        data.level=level;
        if (logStr.length()<MAX_LOGSTR) {
            strcpy(data.text,logStr.c_str());
        }
        else
        {
            String left=logStr.substring(0,MAX_LOGSTR-4)+"...";
            strcpy(data.text,left.c_str());
        }
        time_t now=timesync::TimeManager::now();
        logLog.write(now,data);
        Serial.print(timesync::TimeManager::hrfTime(&now));
        Serial.print(" *Log: ");
        Serial.println(logStr);
    }
    String logLevelStr(const unsigned int level) {
        switch (level) {
            case logLevel::debug:
                return F("debug");
                break;
            case logLevel::warning:
                return F("warning");
                break;    
            case logLevel::error:
                return F("error");
                break;
            default:
                return F("info");
        }
    }
    
    void logXml() {
        unsigned long rowNr=0;
        SPIFFSLogData<logData> data;
        size_t index=0;
        File f;
         if (!logLog.readRowsFOpen(previousMidnight(timesync::TimeManager::now()),&f)) return;
        while (logLog.readRowsF(&data,&f,index,1)) {
                index++;
                String xmlBuffer=xml::xmlTag("row",false,String("id=\""+String(++rowNr)+"\""));
                xmlBuffer+=xml::xmlTag("tStamp",String(data.timestampUTC));
                xmlBuffer+=xml::xmlTag("level",logLevelStr(data.data.level));
                xmlBuffer+=xml::xmlTag("text",String(data.data.text));
                xmlBuffer+=xml::xmlTag("row",true);
                webserver::sendContent(xmlBuffer);
            }
            f.close();
    }
     void logCsv() {
        SPIFFSLogData<logData> data;
        size_t index=0;
        File f;
        time_t start=previousMidnight(timesync::TimeManager::now())-10*SECS_PER_DAY;
        time_t now=nextMidnight(timesync::TimeManager::now());
        unsigned int count;
        while ((count=logLog.readRowsBetween(
            &data,                // output
            start,      // time start (inclusive)
            now,                  // time end (inclusive)
            index,                    // start index within results
            1                    // max number of rows to fetch
            ))) {
                index++;
                    String csvBuffer=csvUtil::csvTime(&data.timestampUTC)+CSV_SEPARATOR_COL+logLevelStr(data.data.level)+CSV_SEPARATOR_COL+String(data.data.text)+CSV_SEPARATOR_COL CSV_SEPARATOR_ROW;
                    webserver::sendContent(csvBuffer);
                }
    }
    void clearLog() {
        dir::rmDir(String(DIR_LOGS)+"/");
    }
}