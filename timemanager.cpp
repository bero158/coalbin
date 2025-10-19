#include "settings.h"
#include "timesync.h"
#include "database.h"
#include "config.h"

namespace timesync {
    bool TimeManager::rtcExists_=false;
    time_t TimeManager::started_=0;
    unsigned long TimeManager::lastNtpSyncAttemptMs_=0;
    void TimeManager::setup() {
        time_t rtcT=0;
        time_t buildT=buildTime();
        lastNtpSyncAttemptMs_=0;
        LOG_DEBUG(F("timemanager setup - start"));
        TimesyncArduino::setTime(buildT);
        rtcExists_=TimesyncRtc::setup();
        if (rtcExists()) { //RTC module exists
            rtcT=TimesyncRtc::time();
            if (rtcT<buildT) {//something is completely wrong. Set build time
                TimesyncRtc::setTime(buildT);
            }
            LOG_DEBUG(String("RTC Time: ")+String(rtcT))
            TimesyncArduino::setTime(rtcT);
      //      setSyncProvider(TimeManager::syncFunction); //doesn't work, crashes
      //      setSyncInterval(SECS_PER_HOUR); //sync every 1hr
            started_=TimeManager::now();
        }
        else {
                TimesyncArduino::setTime(buildT);
            }

        LOG_DEBUG(F("timemanager setup - end"));
        
    }

    time_t TimeManager::syncFunction() {
        
        //function for background NTP synchronisation
        time_t sync_t=getNtpTime();
        
      //  if (!sync_t && rtcExists()) sync_t=TimesyncRtc::time(); //instantly crashes, don't know why
        //time_t now_t=now();  //now mustn't be called in this function!
        //if (isSignificantDiff(sync_t,now_t)) return 0;
        return sync_t;
    }
     String TimeManager::hrfTime(const time_t *time) {
        tm *timeStruct;
        char buffer[40];
        timeStruct=gmtime(time);
        size_t size=strftime(buffer,40,"%F %T",timeStruct);
        return (size)? String(buffer):emptyString;
    }
    String TimeManager::webTime(const time_t *time) {
        tm *timeStruct;
        char buffer[40];
        timeStruct=gmtime(time);
        size_t size=strftime(buffer,40,"%a, %d %b %Y %T GMT",timeStruct);
        return (size)? String(buffer):emptyString;
    }
    
    time_t TimeManager::buildTime() {
        return DateTime(__DATE__,__TIME__).unixtime()+BUILD_TIMEZONE*SECS_PER_HOUR;
    }

    void TimeManager::update() {
        if (timeSinceNtpUpdateMs()>=ntpSyncAttemptMs_) syncFromNtp();
    }
    unsigned long TimeManager::timeSinceNtpUpdateMs() {
        unsigned long now=millis();
        return (now-lastNtpSyncAttemptMs_);
    }
    unsigned long TimeManager::timeUntilNtpUpdateMs() {
        return (ntpSyncAttemptMs_-timeSinceNtpUpdateMs());
    }
    void TimeManager::setRtcTime(time_t ntpTime) {
        if (!ntpTime) return;
        TimesyncRtc::setTime(ntpTime);
    }
    void TimeManager::syncFromNtp(bool checkLostPower,time_t ntpTime) {
        lastNtpSyncAttemptMs_=millis();
        if (!ntpTime) ntpTime=getNtpTime();
        if (!ntpTime) return;
        if (rtcExists()) {
            if (checkLostPower)
                if (TimesyncRtc::lostPower()) {
                    setRtcTime(ntpTime);
                    setTime(ntpTime);
                    return;
                }
            time_t rtcTime=getRtcTime();
            if (!isSignificantDiff(ntpTime,rtcTime)) { //ignore mistake
            if (diff(rtcTime,ntpTime)>10) //sync only if the difference is greater than 10s
                setRtcTime(ntpTime);
                setTime(ntpTime);
            }
        } else {
            //rtc doesn't exist or is broken
            setTime(ntpTime);
            if (!started_)
                started_=TimeManager::now();
        }
        
    }
    time_t TimeManager::getNtpTime() {
        TimesyncNTP tsNtp;
        time_t ntpTime=0;
        tsNtp.setServerIP(config::getValue(config::eSetType::timeserver));
        ntpTime=tsNtp.time();
        return ntpTime;
    }
}