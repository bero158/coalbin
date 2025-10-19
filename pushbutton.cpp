#include "pushbutton.h"
PushButton::press PushButton::update() {
if (Bounce::update()) {
        if (rose()) return press::down;
        if (fell()) {
            if (!longpressActive) {
                return press::shortpress;
                }
            else
                {
                    longpressActive=false;
                    return press::up;
                }
        }
            
    };
    if (read()==HIGH && duration()>=longPresInterval_ && !longpressActive) {
        longpressActive=true;
        return press::longpress;
    }
    return press::none;
}