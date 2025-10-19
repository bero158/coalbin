#include <RTClib.h>
#include "settings.h"
#include "timesync.h"
#include "database.h"
namespace timesync {
    #ifdef ENABLE_RTC
    static RTC_DS3231 rtc;
    bool TimesyncRtc::setup() {
        if (!rtc.begin()) {
            return false;
        }
        return true;
    }
    time_t TimesyncRtc::time(){
        LOG_DEBUG(F("TimesyncRtc - Get Now"));
        
        DateTime now = RTC_DS3231::now();
        LOG_DEBUG(String(now.unixtime()));
        return now.unixtime();
    }

    bool TimesyncRtc::setTime(time_t rawTime) {
        LOG_DEBUG(F("TimesyncRtc - Set Time"));
        uint32_t time32=rawTime;
        RTC_DS3231::adjust(DateTime(time32));
        LOG_DEBUG(String(rawTime));
    return true;
    }
    bool TimesyncRtc::lostPower() {
        return rtc.lostPower();
    }
    #else
    bool TimesyncRtc::setup() {
           return false;
    }
    time_t TimesyncRtc::time(){
        return 0;
    }
    bool TimesyncRtc::setTime(time_t rawTime) {
    return false;
    
    }
    bool TimesyncRtc::lostPower() {
        return false;
    }
    #endif
    
}


