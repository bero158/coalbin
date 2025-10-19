#include "binled.h"
#include <jled_base.h>
#include <jled.h>
#include "settings.h"
namespace binled {
    jled::JLed binLed = JLed(LED_BINBTN);
    void mode(ledMode reqMode) {
        
        switch (reqMode) {
            case ledMode::on:
                binLed.On();
                update();
                break;
            case ledMode::off:
                binLed.Off();
                update();
                break;
            case ledMode::emptyBin:
                binLed.Blink(300,300).Forever();
            break;
            case ledMode::wifiInConfigMode:
               binLed.On();
               update();
            break;
            case ledMode::forgetWiFi:
               binLed.Blink(100,100).Breathe(500).DelayAfter(200).Forever();
               break;
            case ledMode::live:
               binLed.Blink(50,10000).Forever();
               break;
        }
    }
    void setup() {
        mode(ledMode::off);
    }
    void update() {
        binLed.Update();   
    }
}