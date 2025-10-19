#include "settings.h"
#include "global.h"
#include "dataprocessing.h"
#include "database.h"
#include "sensors.h"
#include "timesync.h"
#include "mqtt.h"
#include "weatherunderground.h"
namespace dataprocessing {
    time_t _lastFeed = 0;
    unsigned long lastDbStore=millis();
    unsigned long consumedSinceLastFillUpMsCache=0;
    void setup() {
        consumedSinceLastFillUpMsCache=Database::consumedSinceLastFillUp();
    }


    void dbStore() {
        lastDbStore=millis();
       // Database::feed(g_feeder.totalRunDuration(),g_feeder.timeOfLastFeed()); //has to be now because feeding can start before midnight
       Database::feed(g_feeder.totalRunDuration(),timesync::TimeManager::now());
        consumedSinceLastFillUpMsCache+=g_feeder.totalRunDuration();
        g_feeder.totalRunDurationReset();
    }

    void update() {
        if (millis()-lastDbStore>=60*SECS_PER_MIN*1000) {//store once per 30 minutes
            dbStore();
        }
    }
    unsigned long consumedSinceLastFillUpMs() {
        return consumedSinceLastFillUpMsCache+g_feeder.totalRunDuration();
    }
    void fillup() {
        dbStore();
        Database::fillup(consumedSinceLastFillUpMs());
        consumedSinceLastFillUpMsCache=0;
        mqtt::force();
    }

    time_t timeOfLastFeed() {
        time_t last=g_feeder.timeOfLastFeed();
        return (last)? last:Database::lastFeed();
    }
    
    time_t timeOfLastFillUp() {
        return Database::lastFillUp();
    }

    unsigned long calcWeightFromMsG(unsigned long consumedMs) { //consumed in gramms
        double timeToEmpty=config::getValue(config::eSetType::empty).toDouble();
        if (!timeToEmpty) return 0;
        double volume=config::getValue(config::eSetType::vol).toDouble();
        return consumedMs*volume/timeToEmpty;
    }
    unsigned long calcWeightFromMs(unsigned long consumedMs) {
        return calcWeightFromMsG(consumedMs)/1000;
        
    }

    unsigned long consumedSinceLastFillUpWeight() {
        unsigned long consumedMs=consumedSinceLastFillUpMs();
        return calcWeightFromMs(consumedMs);    
    }
    float boilerRoomTemperature() {
        #ifndef ENABLE_DHT_SENSOR
        return NAN;
        #endif
        return sensors::temperatureDht();
  
    }
    float boilerRoomHumidty() {
        #ifndef ENABLE_DHT_SENSOR
        return NAN;
        #endif
        return sensors::humidityDht();
  
    }
    float boilerRoomTemperatureAvg() {
        #ifndef ENABLE_DHT_SENSOR
        return NAN;
        #endif
        return sensors::temperatureDhtAvg();
  
    }
    float boilerRoomHumidtyAvg() {
        #ifndef ENABLE_DHT_SENSOR
        return NAN;
        #endif
        return sensors::humidityDhtAvg();
  
    }
    unsigned long actualBinPerc() {
        long perc;
        unsigned long timeToEmpty=config::getValue(config::eSetType::empty).toInt();
        if (!timeToEmpty) return 0;
        unsigned long consumedMs=consumedSinceLastFillUpMs();
        perc=100-(consumedMs/(timeToEmpty*10));
        return (perc>0)? perc:0;
    }
    bool feeding() {
        return g_feeder.feeding();
    }
float outdoorTemperature() {
    #ifdef ENABLE_WEATHERUNDERGROUND
        return weatherUnderground::wu.temp;
    #else
        return NAN;
    #endif
}
float outdoorAvgTemperature() {
    #ifdef ENABLE_WEATHERUNDERGROUND
        return weatherUnderground::resetOutdoorAvgTemp();
    #else
        return NAN;
    #endif
}
float sensor(const unsigned int index) {
    #ifndef ENABLE_DS1820_SENSORS
    return NAN;
    #endif
    float dsTemp=sensors::temperatureDs(index);
    return dsTemp;
}
    unsigned long consumedSinceLastFillUpS() {
        return consumedSinceLastFillUpMs()/1000;
    }

    float sensorAvg(const unsigned int index) {
    #ifndef ENABLE_DS1820_SENSORS
    return NAN;
    #endif
    float dsTemp=sensors::temperatureDsAvg(index);
    return dsTemp;
}
    
}