#pragma once
class StopWatch {
    private:
    unsigned long startTime_=0;
    unsigned long stopTime_=0;
    bool running_=false;
    protected:
    inline void setStartTime(unsigned long time) {startTime_=time;};
    inline void setStopTime(unsigned long time) {stopTime_=time;};
    inline void setRunning(bool running) {running_=running;};
    public:
    void start();
    unsigned long stop();
    bool running();
    unsigned long getInterval();
    inline unsigned long startTime() {return startTime_;};
    inline unsigned long stopTime() {return stopTime_;};
};

class StopWatchLimit : StopWatch {
    private:
    unsigned long limit_;
    void setLimit(unsigned long limit);
    unsigned long limit();
    bool isOverLimit();
};