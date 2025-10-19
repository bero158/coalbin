
#include "settings.h"
#include <time.h>
#include <TimeLib.h>
#include "csvutil.h"
namespace csvUtil {
    String alignNr(const unsigned int nr) {
        String ret=String(nr);
        if (ret.length()==1) ret=String("0")+ret;
        return ret;
    }
    String csvTime(const time_t *timestamp) {
        tm *time=gmtime(timestamp);
        return String(time->tm_year+1900)+"-"+
                    alignNr(time->tm_mon+1)+"-"+
                    alignNr(time->tm_mday)+" "+
                    alignNr(time->tm_hour)+":"+
                    alignNr(time->tm_min)+":"+
                    alignNr(time->tm_sec);
    }
}