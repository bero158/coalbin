#include <arduino.h>
#include "settings.h"
#include "system.h"
#include "database.h"
#include "binled.h"
#include "dataprocessing.h"
#include <WiFiManager.h>
namespace cbinsystem {
    void restart(String reason) {
        dataprocessing::dbStore();
        LOG_INFO(String(F("Restart - "))+reason)
        #ifdef ENABLE_BINLED
            binled::mode(binled::ledMode::on);
        #endif
        delay(5000);
        WiFi.disconnect(true);
        #ifdef ENABLE_BINLED
            binled::mode(binled::ledMode::off);
        #endif
        Database::end();
        ESP.restart();
        delay(5000);
    }
}