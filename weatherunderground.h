#define WUNDERGROUND "http://api.weather.com"
//#define WUNDERGROUND "104.90.178.62"
namespace weatherUnderground {
    void setup();
    bool update();
    float resetOutdoorAvgTemp(); //returns avg temperature for fillups store
    String nearestStation();
    String station();
    struct wuData {
        float temp;
        unsigned int humi;
        float pressure;
        const char *observation_time;
        };
    
    extern wuData wu;
    
}