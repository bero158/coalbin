#include "stopwatch.h"
#include "Arduino.h"


void StopWatch::start() {
    setStartTime(millis());
    setRunning(true);
}

unsigned long StopWatch::stop() {
    setStopTime(millis());
    setRunning(false);
    return getInterval();
}

bool StopWatch::running() {
    return  running_;
}

unsigned long StopWatch::getInterval() {
    if (running()) return millis()-startTime();
    return stopTime()-startTime();
}

void StopWatchLimit::setLimit(unsigned long limit) {
    limit_=limit;
}

unsigned long StopWatchLimit::limit() {
    return limit_;
}

bool StopWatchLimit::isOverLimit() {
    return getInterval()>limit();
}
