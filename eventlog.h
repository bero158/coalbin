#pragma once
#include "WString.h"
#include "TimeLib.h"
namespace eventLog {
    bool setup();
    void update();
    //logging
    enum logLevel {
        debug,
        info,
        warning,
        error
    };
    void log(const String &logStr,logLevel level=logLevel::info);
    void logXml();
    void logCsv();
    void clearLog();
}