#include "settings.h"
#include "SPIFFSLogger.h"
#include "dir.h"
#include <stdlib.h>
#include <SPI.h>
#include <FS.h>
#include <string>
#include "database.h"
#include "webserver.h"
#include <ESP8266WebServer.h>
#include "config.h"
#include "xml.h"
#include "timesync.h"
#include "dataprocessing.h"
#include "average.h"
#include "csvutil.h"
#define DIR_FEEDS "/feeds"
#define DIR_FILLUPS "/fillups2"
#define MAX_READ 10
namespace Database {
    struct dailyData {
        float temperatureBoilerRoom;
        float humidityBoilerRoom;
        float temperatureForward; 
        float temperatureBackward;
        float coalConsumptionWeight;
        float coalConsumptionMs;
    };
   
    struct feedData {
        unsigned long interval;
        float outTemp;
    };
    struct fillUpData {
        unsigned long interval;
        float outTemp;
    };
    SPIFFSLogger<feedData> feedLog(DIR_FEEDS,180);
    SPIFFSLogger<fillUpData> fillupLog(DIR_FILLUPS, 180);
    
    void end() {
        SPIFFS.end();
    }
   


    bool setup() {
        LOG_DEBUG(F("Database setup start"));
        time_t now=timesync::TimeManager::now();
        fillupLog.init(now);
        feedLog.init(now);
        //dir::rmDir(String(DIR_LOGS)+"/");//empty log at start
        update();
        LOG_DEBUG(F("Database setup end"));
        return true;
    }
    void update() {
        time_t now=timesync::TimeManager::now();
        feedLog.process(now);
        fillupLog.process(now);
    }
    
    bool fillup(unsigned long consumedMs) {
        fillUpData data;
        time_t actualTime=timesync::TimeManager::now();
        time_t lastFillUpTime=lastFillUp();
        data.interval=consumedMs;
        data.outTemp=avgTemp(lastFillUpTime,actualTime);
        return (fillupLog.write(actualTime,data))? true:false;
    }
    bool feed(unsigned long runTime, time_t lastFeed) {
        if (!runTime) return false;
        feedData data;
        data.interval=runTime;
        data.outTemp=dataprocessing::outdoorAvgTemperature();
        return (feedLog.write(lastFeed,data))? true:false;      
    }
    
   
   
    //statistics
    time_t lastFeed() {
        SPIFFSLogData<feedData> data;
        if (feedLog.latestRecord(&data))
            return data.timestampUTC;
        return 0;
    }
    time_t lastFillUp() {
        SPIFFSLogData<fillUpData> data;
        if (fillupLog.latestRecord(&data))
            return data.timestampUTC;
        return 0;
    }
    unsigned long consumedSinceLastFillUp() {
        time_t start=lastFillUp();
        if (!start) return 0;
        start +=1;
        size_t index=0;
        unsigned long sum=0;
        const time_t now = timesync::TimeManager::now()+84000;
        SPIFFSLogData<feedData> data;
        while (feedLog.readRowsBetween(
                       &data,                // output
                       start,      // time start (inclusive)
                       now,                  // time end (inclusive)
                       index++,                    // start index within results
                       1                    // max number of rows to fetch
            )) {
                sum+=data.data.interval;
            }
        return sum;
    }
    void feedXml() {
        const time_t start= feedLog.firstRecordTimestampUTC();
        size_t index=0;
        unsigned long rowNr=0;
        const time_t now = timesync::TimeManager::now()+84000;
        SPIFFSLogData<feedData> data[MAX_READ];
        unsigned int count;
        while ((count=feedLog.readRowsBetween(
                       data,                // output
                       start,      // time start (inclusive)
                       now,                  // time end (inclusive)
                       index,                    // start index within results
                       MAX_READ                    // max number of rows to fetch
            ))) {
                index+=MAX_READ;
                for (unsigned int n=0;n<count;n++) {
                String xmlBuffer=xml::xmlTag("row",false,String("id=\""+String(++rowNr)+"\""));
                xmlBuffer+=xml::xmlTag("tStamp",String(data[n].timestampUTC));
                xmlBuffer+=xml::xmlTag("interval",String(data[n].data.interval/1000));
                xmlBuffer+=xml::xmlTag("outt",String(data[n].data.outTemp));
                double weight=dataprocessing::calcWeightFromMsG(data[n].data.interval);
                xmlBuffer+=xml::xmlTag("weight",String(weight/1000,3));
                xmlBuffer+=xml::xmlTag("row",true);
                webserver::sendContent(xmlBuffer);
                }
            }
        
    }
    float avgTemp(const time_t startTime,const time_t endTime) {
        size_t index=0;
        iAvg<float> avgTemp;
        SPIFFSLogData<feedData> data[MAX_READ];
        unsigned int count;
        while ((count=feedLog.readRowsBetween(
                       data,                // output
                       startTime,      // time start (inclusive)
                       endTime,                  // time end (inclusive)
                       index,                    // start index within results
                       MAX_READ                    // max number of rows to fetch
            ))) {
                index+=MAX_READ;
                for (unsigned int n=0;n<count;n++) avgTemp.add(data[n].data.outTemp);
            }
        return avgTemp.reset();
    }
   
    void feedCsv() {
        time_t start=feedLog.firstRecordTimestampUTC();
        size_t index=0;
        const time_t now = timesync::TimeManager::now()+84000;
        SPIFFSLogData<feedData> data[MAX_READ];
        unsigned int count;
        while ((count=feedLog.readRowsBetween(
                       data,                // output
                       start,      // time start (inclusive)
                       now,                  // time end (inclusive)
                       index,                    // start index within results
                       MAX_READ                    // max number of rows to fetch
            ))) {
                index+=MAX_READ;
                for (unsigned int n=0;n<count;n++) {
                    String csvBuffer=csvUtil::csvTime(&data[n].timestampUTC)+CSV_SEPARATOR_COL
                    +String(data[n].data.interval/1000)+CSV_SEPARATOR_COL
                    +String(dataprocessing::calcWeightFromMs(data[n].data.interval))
                    +String(data[n].data.outTemp)+CSV_SEPARATOR_COL
                    +CSV_SEPARATOR_ROW;
                    webserver::sendContent(csvBuffer);
                }
            }
        
    }

    void fillUpsXml() {
        time_t lastRecordUTC =0;
        const time_t start= fillupLog.firstRecordTimestampUTC();
        const time_t now = timesync::TimeManager::now()+SECS_PER_DAY;
        unsigned long rowNr=0;
        SPIFFSLogData<fillUpData> data[MAX_READ];
        size_t index=0;
        unsigned int count;
        while ((count=fillupLog.readRowsBetween(
                       data,                // output
                       start,      // time start (inclusive)
                       now,                  // time end (inclusive)
                       index,                    // start index within results
                       MAX_READ                    // max number of rows to fetch
            ))) {
                index+=MAX_READ;
                for (unsigned int n=0;n<count;n++) {
                    String xmlBuffer=xml::xmlTag("row",false,String("id=\""+String(++rowNr)+"\""));
                    xmlBuffer+=xml::xmlTag("tStamp",String(data[n].timestampUTC));
                    xmlBuffer+=xml::xmlTag("interval",String(data[n].data.interval/1000));
                    xmlBuffer+=xml::xmlTag("weight",String(dataprocessing::calcWeightFromMs(data[n].data.interval)));
                    if (lastRecordUTC) xmlBuffer+=xml::xmlTag("avgTemp",String(data[n].data.outTemp));
                    xmlBuffer+=xml::xmlTag("row",true);
                    webserver::sendContent(xmlBuffer);
                    lastRecordUTC=data[n].timestampUTC;
                }
            }
    }
     void fillUpsCsv() {
        const time_t start= fillupLog.firstRecordTimestampUTC();
        const time_t now = timesync::TimeManager::now()+SECS_PER_DAY;
        SPIFFSLogData<fillUpData> data[MAX_READ];
        size_t index=0;
        unsigned int count;
        while ((count=fillupLog.readRowsBetween(
                       data,                // output
                       start,      // time start (inclusive)
                       now,                  // time end (inclusive)
                       index,                    // start index within results
                       MAX_READ                    // max number of rows to fetch
            ))) {
                index+=MAX_READ;
                for (unsigned int n=0;n<count;n++) {
                    String csvBuffer=csvUtil::csvTime(&data[n].timestampUTC)+CSV_SEPARATOR_COL+String(data[n].data.interval/1000)+CSV_SEPARATOR_COL+String(dataprocessing::calcWeightFromMs(data[n].data.interval))+CSV_SEPARATOR_COL+String(data[n].data.outTemp)+CSV_SEPARATOR_ROW;
                    webserver::sendContent(csvBuffer);
                }
            }
    }
    feedData dailyFeed(File *f, time_t *day) {
        unsigned long sum=0;
        size_t index=0;
        size_t count;
        *day=0;
        feedData out;
        iAvg<float> avgTemp;
        SPIFFSLogData<feedData> data[MAX_READ];
        while ((count=feedLog.readRowsF(data,f,index,MAX_READ))) {
                if (index==0) *day=previousMidnight(data[0].timestampUTC);
                for (size_t n=0;n<count;n++) {
                    sum +=data[n].data.interval;
                    avgTemp.add(data[n].data.outTemp);
                }
                index +=count;
            }
            out.interval=sum;
            out.outTemp=avgTemp.reset();
        return out;
    }
    feedData dailyFeed(const time_t date) {
        File f;
        time_t day;
        feedData out;
        out.interval=0;
        out.outTemp=NAN;
        if (!feedLog.readRowsFOpen(date,&f)) return out;
        out=dailyFeed(&f,&day);
        f.close();
        return out;
    }

    void dailyFeedCsv() {
        time_t day=0;
        feedData data;
        Dir d=SPIFFS.openDir(DIR_FEEDS);
        File f;
        while(d.next()) {
            if (!d.isFile()) continue;
            f=d.openFile("r");
            if (!f) break;        
            data=dailyFeed(&f,&day);
            f.close();
            if (data.interval>0) {
                String csvBuffer=csvUtil::csvTime(&day)+CSV_SEPARATOR_COL
                +String(data.interval/1000)+CSV_SEPARATOR_COL
                +String(data.outTemp)+CSV_SEPARATOR_COL                    
                +String(dataprocessing::calcWeightFromMs(data.interval))+CSV_SEPARATOR_COL CSV_SEPARATOR_ROW;                  
                webserver::sendContent(csvBuffer);
            }
        }
            
    }


    void feedPerDayXml() {
        unsigned long rowNr=0;
        time_t day=0;
        feedData data;
        Dir d=SPIFFS.openDir(DIR_FEEDS);
        File f;
        while(d.next()) {
            if (!d.isFile()) continue;
            f=d.openFile("r");
            if (!f) break;        
            data=dailyFeed(&f,&day);
            f.close();
                if (data.interval>0) {
                    String xmlBuffer=xml::xmlTag("row",false,String("id=\""+String(++rowNr)+"\""));
                    xmlBuffer+=xml::xmlTag("tStamp",String(day));
                    xmlBuffer+=xml::xmlTag("interval",String(data.interval/1000));
                    xmlBuffer+=xml::xmlTag("outt",String(data.outTemp));
                    xmlBuffer+=xml::xmlTag("weight",String(dataprocessing::calcWeightFromMs(data.interval)));
                    xmlBuffer+=xml::xmlTag("row",true);
                    webserver::sendContent(xmlBuffer);
                }
        }
    }
    
    
     void clearDb() {
        dir::rmDir(String(DIR_FILLUPS)+"/");
        dir::rmDir(String(DIR_FEEDS)+"/");
    }
}