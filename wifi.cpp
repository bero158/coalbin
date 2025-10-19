//#include <ArduinoOTA.h>
//#include <Esp.h>
#include "settings.h"
#include <ESP8266mDNS.h>
#include <WiFiManager.h> // --> https://github.com/tzapu/WiFiManager
#include "database.h"
#ifdef ENABLE_BINLED
    #include "binled.h"
#endif
#include "system.h"
#include <FS.h>
#include <TimeLib.h>
#include "config.h"
#include "wifi.h"

namespace WifiHelper {
    WiFiClient client;
    String hostName(HOSTNAME);
    unsigned long wifiDisconnectTime=0; //workaround of broken wifi reconnect
    String getHostName() {
        return hostName;
    }
    void forgetWiFi() {
        config::setValue(config::eSetType::ssid,emptyString);
        config::setValue(config::eSetType::ip,emptyString); //ip has to be deleted too because setAPCallback cripples autoconnect somehow.
        config::writeFile();
        WiFiManager wifiManager;
        wifiManager.resetSettings();
        cbinsystem::restart(F("Forget WiFi request"));

    }
    void   wifiCheck() {
        if (WiFi.status() != WL_CONNECTED) {
            if (!wifiDisconnectTime) {
            wifiDisconnectTime=millis();
            return;
            }
            if (millis() - wifiDisconnectTime> 5*SECS_PER_MIN*1000) {
            cbinsystem::restart(F("WiFi signal lost"));
            }
            return;
        }
    wifiDisconnectTime=0;
    }  
  void update() {
      wifiCheck();
      MDNS.update();
  }

    void configModeCallback (WiFiManager *myWiFiManager) {
        #ifdef ENABLE_BINLED
            binled::mode(binled::ledMode::wifiInConfigMode);
        #endif
        Serial.println(F("Entered config mode"));
        Serial.println(WiFi.softAPIP());
        Serial.println(F("Wifi Manager"));
        Serial.println(F("Please connect to AP"));
        Serial.println(myWiFiManager->getConfigPortalSSID());
        Serial.println(F("To setup Wifi Configuration"));
     }

    // converts the dBm to a range between 0 and 100%
    int getWifiQuality() {
        int32_t dbm = WiFi.RSSI();
        if (dbm <= -100) {
            return 0;
        } else if (dbm >= -50) {
            return 100;
        } else {
            return 2 * (dbm + 100);
        }
    }
      String ssid;
        String wifiPasswd;
  
    bool setup() {
        //Custom Station (client) Static IP Configuration - Set custom IP for your Network (IP, Gateway, Subnet mask)
        IPAddress ip,gw,mask,dns;
        String ipAddress(config::getValue(config::eSetType::ip));
        
        hostName += String(ESP.getChipId(), HEX);
        
        LOG_DEBUG(String(F("IP: ")))
        
        WiFi.setAutoConnect (true);
        WiFi.setAutoReconnect (true);

        if (ipAddress!=emptyString) {
            ip.fromString(ipAddress);
            gw.fromString(config::getValue(config::eSetType::gw));
            mask.fromString(config::getValue(config::eSetType::mask));
            dns.fromString(config::getValue(config::eSetType::dns));
        }
        ssid=config::getValue(config::eSetType::ssid);
        wifiPasswd=config::getValue(config::eSetType::wifip);
        WiFiManager wifiManager;
        wifiManager.setConfigPortalTimeout(180);
        wifiManager.setConnectTimeout(60);
        wifiManager.setAPCallback(configModeCallback);
        

        if (ssid!=emptyString) {
            Serial.println("SSID set from config");
            //static SSID setting w/o wifimanager
            if (ip.isSet()) WiFi.config(ip,gw,mask,dns);
            WiFi.mode(WIFI_STA);
            WiFi.begin(ssid.c_str(),wifiPasswd.c_str());
        }
        else {
            Serial.println("wifimanager");
            //The combination SSID unset and IP set doesn't work.
            //setting IP doesn't work in wifimanager in any way. WifiManager always returns 'already connected' even it's called directly after WiFi.disconnect();
     //    if (ip.isSet()) WiFi.config(ip,gw,mask,dns); //dns can't be set through wifiManager
            //if (ip.isSet()) wifiManager.setSTAStaticIPConfig(ip,gw,mask); //somehow disables autoconfig. Don't do it. Use WiFi.config at the end instead.

            WiFi.begin();
        }
            //WiFiManager
            //Local intialization. Once its business is done, there is no need to keep it around
            
            //wifi manager based setting
            if (!wifiManager.autoConnect((const char *)hostName.c_str())) {// new addition
                LOG_WARN(F("WiFi not connected!"));
                delay(3000);
                cbinsystem::restart(F("Wifi not connected"));
                return false;
            }
           
        #ifdef ENABLE_BINLED
            binled::mode(binled::ledMode::off);
        #endif
        LOG_INFO(String(F("SSID: "))+WiFi.SSID());
        LOG_INFO(String(F("MAC: "))+WiFi.macAddress());
        LOG_INFO(String(F("IP Address: "))+WiFi.localIP().toString());
        LOG_INFO(String(F("Gateway: "))+WiFi.gatewayIP().toString());
        LOG_INFO(String(F("Mask: "))+WiFi.subnetMask().toString());
        LOG_INFO(String(F("DNS: "))+WiFi.dnsIP().toString());
        //wifiManager.setDebugOutput(true);
        // print the received signal strength:
        LOG_INFO(String(F("Signal Strength (RSSI): "))+String(getWifiQuality())+"%");
        MDNS.begin(hostName);
        MDNS.addService("http", "tcp", 80);
        
        return true;
    }

    
}
