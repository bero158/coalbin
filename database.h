#pragma once
#include "config.h"
#include "TimeLib.h"
namespace Database {
    bool setup();
    void end();
    bool fillup(unsigned long);
    bool feed(const unsigned long runTime,const time_t lastFeed);
    bool sensor(const char *sensor_id, const time_t timetStamp,float value);
    void update();

//statistics
    time_t lastFeed();
    time_t lastFillUp();
    void fillUpsXml();
    void feedXml();
    void fillUpsCsv();
    void feedCsv();
    void clearDb();
    float avgTemp(const time_t startTime,const time_t endTime);
    void dailyFeedCsv();
    void feedPerDayXml();
    unsigned long consumedSinceLastFillUp();
}