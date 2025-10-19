#include "settings.h"
#include <DHT_U.h>
#ifdef ENABLE_DS1820_SENSORS
    #include <OneWire.h>
    #include <DallasTemperature.h>
#endif
#include "database.h"
#include "sensors.h"
#include "average.h"
#include "cputimer.h"
namespace sensors {
    cpuTimer dhtTimer;
    cpuTimer dsTimer;
    iAvg<float> avgDsTemp[ONE_WIRE_MAX_DEVICE];
    iAvg<float> avgDhtTemp;
    iAvg<float> avgDhtHum;
    unsigned int dsCount=0;
    float _dhtHum=NAN;
    float _dhtTemp=NAN;
    bool farenheit=false;

    #ifdef ENABLE_DHT_SENSOR
        DHT_Unified dht(DHTPIN,DHTTYPE);
    #endif
    #ifdef ENABLE_DS1820_SENSORS
        OneWire oneWire(ONE_WIRE_BUS);
        DeviceAddress oneWireDevAddr[ONE_WIRE_MAX_DEVICE];
        DallasTemperature DSensors(&oneWire);
    #endif
    float temperatureDsAvg(const unsigned long index) {
        if (index<dsCount) {
            return avgDsTemp[index].reset();
        }
        return NAN;
    }
    float temperatureDhtAvg() {
            return avgDhtTemp.reset();
    }
     float humidityDhtAvg() {
            return avgDhtHum.reset();
    }
    float temperatureDs(const unsigned int index) {
        #ifdef ENABLE_DS1820_SENSORS
            float temp;
            if (index>=ONE_WIRE_MAX_DEVICE) return NAN;
            if (farenheit) {
            temp = DSensors.getTempF(oneWireDevAddr[index]);
            if(temp == DEVICE_DISCONNECTED_F) {
                return NAN;
            }
            }
            else
            {
            temp = DSensors.getTempC(oneWireDevAddr[index]);
            if(temp == DEVICE_DISCONNECTED_C) {
                return NAN;
            }
            }
        
            return temp;    
        #else
            return NAN;
        #endif
    }
    
    

    void setup() {
        farenheit=(config::tempUnit()==config::eTempUnit::farenheit);
        LOG_DEBUG(F("sensors setup - start"))
        #ifdef ENABLE_DHT_SENSOR
            pinMode(DHTPIN,INPUT);
            dht.begin();
        #endif
        #ifdef ENABLE_DS1820_SENSORS
            DSensors.begin();
            // report parasite power requirements
            if (DSensors.isParasitePowerMode()) LOG_INFO(F("OneWire DS - Parasite power is ON"));

            //looking for OneWire devices
            oneWire.reset_search();
            while (oneWire.search(oneWireDevAddr[dsCount]) && dsCount<ONE_WIRE_MAX_DEVICE) {
                if (DSensors.validFamily(oneWireDevAddr[dsCount]))
                {
                    dsCount++;
                    LOG_DEBUG(String(F("OneWire DS device: "))+String((unsigned int) oneWireDevAddr[dsCount]))
                    LOG_DEBUG(String(F("Valid Family: "))+ (DSensors.validFamily(oneWireDevAddr[dsCount]))? F("Yes"):F("No"))
                    LOG_DEBUG(String(F("Power Supply: "))+ (DSensors.readPowerSupply(oneWireDevAddr[dsCount]))? F("Yes"):F("No"))
                }
            }
                LOG_DEBUG(String(F("OneWire DS devices found: "))+String(dsCount))
                DSensors.requestTemperatures();
                for (unsigned int n=0;n<dsCount;n++) {
                    LOG_DEBUG(String(F("DS Temperature: "))+String(temperatureDs(n)))
                }
            DSensors.setWaitForConversion(false); //non-blocking requests
            DSensors.requestTemperatures();
        #endif
        LOG_DEBUG(F("sensors setup - end"));


    }
    float toFahrenheit(const float tempC) {
        return tempC * 1.8 + 32;
    }
    float temperatureDht() {
            return _dhtTemp;
    }
    float humidityDht() {
        return _dhtHum;
    }

    void update() {
        #ifdef ENABLE_DS1820_SENSORS
            if (dhtTimer.isOverTimeS(12)) {
                for (unsigned long i=0;i<dsCount;i++) {
                    float dsTemp=temperatureDs(i);
                    if (!isnan(dsTemp)) avgDsTemp[i].add(dsTemp);
                }
                DSensors.setWaitForConversion(false); //non-blocking requests
                DSensors.requestTemperatures();
            }
        #endif
        #ifdef ENABLE_DHT_SENSOR
        sensors_event_t event;
        if (dsTimer.isOverTimeS(30)) {
                dht.humidity().getEvent(&event);
                _dhtHum=event.relative_humidity;
                dht.temperature().getEvent(&event);
                _dhtTemp=event.temperature;
                if (!isnan(_dhtHum)) avgDhtHum.add(_dhtHum);
                if (!isnan(_dhtTemp)) avgDhtTemp.add(_dhtTemp);
            }
        #endif
    }
}