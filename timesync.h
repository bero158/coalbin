#pragma once
#include <TimeLib.h>
#include <RTClib.h>
#include <WiFiUdp.h>
namespace timesync {
   #define NTP_PACKET_SIZE 48 // NTP time is in the first 48 bytes of message
   #define NTP_LOCALPORT 8888  // local port to listen for UDP packets

    class TimesyncRtc {
       // RTC_DS3231 rtc=RTC_DS3231;
        public:
        static bool setup();
        static bool setTime(time_t time);
        static inline float temperature() {return RTC_DS3231::getTemperature();}
        static bool lostPower();
        static time_t time();
    };

    class TimesyncArduino {
        public:
        static time_t time();
        static bool setTime(time_t time);
    };

    class TimesyncNTP {
        protected:
        static const int timeZone = 0;     // UTC
        static bool sendNTPpacket(const IPAddress &address,WiFiUDP &Udp,byte *packetBuffer);
        public:
        static time_t time();
        static void setServerIP(const String &ip);
    };

    class TimeManager {
       // TimesyncArduino tsArduino;
       // TimesyncRtc tsRtc;
        static bool rtcExists_;
        static time_t started_;
        static const time_t significantDiff_=10UL*SECS_PER_DAY;
        static const unsigned long ntpSyncAttemptMs_=6UL*SECS_PER_HOUR*1000UL;
        inline static time_t diff(time_t t1,time_t t2) {return ((t1 > t2) ? t1 - t2 : t2 - t1);}
        static unsigned long lastNtpSyncAttemptMs_;
        static void setLastNtpSyncAttemptMs(unsigned long last) {lastNtpSyncAttemptMs_=last;}
        static time_t syncFunction();
        public:
        static time_t getNtpTime();
        inline static time_t getRtcTime() {return TimesyncRtc::time();}
        static void setup();
        inline static bool rtcExists() {return rtcExists_;};
        inline static bool rtcLostPower() {return TimesyncRtc::lostPower();}
        inline static float rtcTemperature() {return TimesyncRtc::temperature();}
        static String hrfTime(const time_t *time);
        static String webTime(const time_t *time);
        inline static String webTimeB() {time_t bTime=buildTime(); return webTime(&bTime);}
        inline static time_t getTimeFunction() {return TimesyncRtc::time();}
        static void setRtcTime(time_t ntpTime);
        inline static time_t timeOfNextUpdate() {return now()+(timeUntilNtpUpdateMs()/1000);}
        static time_t buildTime();
        inline static time_t now() {return TimesyncArduino::time();}
        inline static bool isSignificantDiff(time_t t1,time_t t2) {return diff(t1,t2)>significantDiff_;}
        static void update();
        static void syncFromNtp(bool checkLostPower=false,time_t ntpTime=0);
        static unsigned long timeUntilNtpUpdateMs();
        static unsigned long timeSinceNtpUpdateMs();
        inline static time_t started() {return started_;} 
        static bool setTime(time_t time) {return TimesyncArduino::setTime(time);}
    };
}