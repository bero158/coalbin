#include "settings.h"
#include "timesync.h"

namespace timesync {
  

    time_t TimesyncArduino::time(){
        time_t tTime=::now();
        return tTime;
    }
    bool TimesyncArduino::setTime(time_t time){
        ::setTime(time);
     
        return true;
    }

   
}