#pragma once
#include "settings.h"
namespace sensors {
    extern unsigned int dsCount;
    void setup() ;
    float temperatureDht();
    float temperatureDs(const unsigned int index=0);
    float humidityDht();
    float humidityDhtAvg();
    float toFahrenheit(float tempC);
    void update();
    float temperatureDhtAvg();
    float temperatureDsAvg(const unsigned long index);

}