#include <Bounce2.h>
#pragma once
#include "stopwatch.h"
class ScrewFeeder : public Bounce {
    protected:
    StopWatch feederStopWatch_;
    unsigned long lastRunDuration_=0;
    unsigned long totalRunDuration_=0;
    time_t timeOfLastFeed_=0;
    bool feeding_=false;
    inline void setLastRunDuration(const unsigned long duration) {lastRunDuration_=duration;}
    inline void setFeeding(bool feeding) {feeding_=feeding;}
    public:
    bool update();
    inline time_t timeOfLastFeed() {return timeOfLastFeed_;}
    inline void setTimeOfLastFeed(const time_t &time) {timeOfLastFeed_=time;}
    inline unsigned long lastRunDuration() {return lastRunDuration_;}
    inline unsigned long totalRunDuration() {return totalRunDuration_;}
    inline void totalRunDurationReset() {totalRunDuration_=0;}
    inline unsigned long totalRunDurationAdd(const unsigned long add) {totalRunDuration_+=add;return totalRunDuration();}
    inline boolean feeding() {return feeding_;}

};