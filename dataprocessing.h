#pragma once
namespace dataprocessing {
    void setup();
    void update();
    time_t timeOfLastFeed();
    time_t timeOfLastFillUp();
    unsigned long consumedSinceLastFillUpWeight();
    unsigned long consumedSinceLastFillUpS();
    float boilerRoomTemperature();
    float boilerRoomTemperatureAvg();
    float boilerRoomHumidty();
    float boilerRoomHumidtyAvg();
    unsigned long actualBinPerc();
    bool feeding();
    void fillup();
    unsigned long calcWeightFromMs(unsigned long consumedMs);
    void dbStore();
    float sensor(const unsigned int index);
    float sensorAvg(const unsigned int index);
    float outdoorTemperature();
    float outdoorAvgTemperature();
    unsigned long calcWeightFromMsG(unsigned long consumedMs); //consumed in gramms (1/1000 of weight unit)
}