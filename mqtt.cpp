#include "settings.h"
#include <WiFiManager.h>
#include <Adafruit_MQTT_Client.h>
#include <Adafruit_MQTT.h>
#include "mqtt.h"
#include "config.h"
#include "system.h"
#include "dataprocessing.h"
#include "database.h"
#include <TimeLib.h>
#include "cputimer.h"
#define MAX_PUBLISHERS 8

namespace mqtt {
    String userName;
    String password;
    String serverName;
    cpuTimer stepTimer;
    cpuTimer publishTimer;
    cpuTimer connectTimer;
    cpuTimer pingTimer;
    uint16_t serverPort;
    WiFiClient client;
    unsigned int publishIterator=0;
    Adafruit_MQTT_Client *mqtt;
    bool MQTT_connect();
    class CBPublish : public Adafruit_MQTT_Publish {
        const config::eSetType _setType;
        public:
        // Notice MQTT paths for AIO follow the form: <username>/feeds/<feedname>
        CBPublish(Adafruit_MQTT_Client *mqtt,config::eSetType setType,String &feedPath) :
            Adafruit_MQTT_Publish(mqtt,(new String(feedPath))->c_str()),
            _setType(setType) {}
        config::eSetType type() {return _setType;}
    };
    CBPublish *publisher[MAX_PUBLISHERS];
    unsigned int pubIndex=0;
    bool addNewFeed(config::eSetType setType) {
        if (pubIndex<MAX_PUBLISHERS) {
            String feedPath=config::getValue(setType);
            if (feedPath.length()>0) {
                publisher[pubIndex++]=new CBPublish(mqtt,setType,feedPath);
                return true;
            }
        }
        return false;
    }
    void configure() {
        serverName=config::getValue(config::eSetType::mqtts);
        userName=config::getValue(config::eSetType::mqttu);
        serverPort=config::getValue(config::eSetType::mqtto).toInt();
        password=config::getValue(config::eSetType::mqttp);
    }
    void setup() {
        #ifndef ENABLE_MQTT 
            return; 
        #endif
        configure();
        if (serverName==emptyString) return;
       
           mqtt= new Adafruit_MQTT_Client(&client, 
            serverName.c_str(),
            serverPort,
            userName.c_str(),
            password.c_str()
            );
            //create feeds (publishers)
            for (unsigned int i = config::eSetType::mqbfd; i<=config::eSetType::mqotm; i++) addNewFeed((config::eSetType) i);
    }
   
    void force() {
        //force transmit all values
        publishTimer.start(0);
    }
    bool publish_float(CBPublish *pub,float value) {
        bool ret=true; //must returen true if value is nan because we don't want disconnect in case of sensor failure.
        if (!isnan(value)) ret=pub->publish(value);
        return ret;
    }
    bool publish(CBPublish *pub) {
        bool ret=false;
        
        if (!MQTT_connect()) return false;
        switch (pub->type()) {
            case config::eSetType::mqbfd:
                ret=pub->publish((uint32_t) dataprocessing::actualBinPerc());
                break;
            #ifdef ENABLE_DHT_SENSOR
            case config::eSetType::mqbrh:
                    ret=publish_float(pub,dataprocessing::boilerRoomHumidtyAvg());
                break;
            case config::eSetType::mqbrt:
                    ret=publish_float(pub,dataprocessing::boilerRoomTemperatureAvg());
                break;
            #endif
            case config::eSetType::mqcsk:
                ret=pub->publish((uint32_t) dataprocessing::consumedSinceLastFillUpWeight());
                break;
            case config::eSetType::mqcss:
                ret=pub->publish((uint32_t) dataprocessing::consumedSinceLastFillUpS());
                break;
            #ifdef ENABLE_DS1820_SENSORS
            case config::eSetType::mqtm1:
                    ret=publish_float(pub,dataprocessing::sensorAvg(0));
                break;
            case config::eSetType::mqtm2:
                    ret=publish_float(pub,dataprocessing::sensorAvg(1));
                break;
            #endif
            case config::eSetType::mqotm:
                    ret=publish_float(pub,dataprocessing::outdoorTemperature());
                break;
            default:
                LOG_DEBUG("MQTT - Unknown Publisher ");
                break;
            }
        return ret;
    }
       
    void update() {
        #ifndef ENABLE_MQTT 
            return; 
        #endif
        bool ret;
        if (WiFi.status() != WL_CONNECTED) {
            publishIterator=0;
            return;
        }
        //ping(); //don't do it. It's slow and useless.
        if (publishTimer.isOverTimeS(600) || (publishIterator && stepTimer.isOverTimeS(10))) { //once every 10 min or when steps area active and every 10s
            ret=publish(publisher[publishIterator++]);
            if (!ret) {
                publishIterator=0;
                LOG_DEBUG(String(" MQTT -  publish failed #")+pubIndex);
            }
            if(publishIterator>=MAX_PUBLISHERS) {
                publishIterator=0;
            }
            if(!publishIterator) {
                mqtt->disconnect(); //it's meaningless to left the connection opened.
            }
        }
    }
    bool MQTT_connect() {
        if (WiFi.status() != WL_CONNECTED) return false;
        if (mqtt->connected()) {
        return true; // Stop if already connected.
        }
        if (connectTimer.isOverTimeS(5*SECS_PER_MIN)) {
            int8_t ret=mqtt->connect();
            if(ret) { // connect will return 0 for connected
                LOG_WARN(String(F("MQTT Connection Failed "))+String(ret)+String(mqtt->connectErrorString(ret)))
                return false;
            } else {
                return true;
            }
        }
        return false;
    }
   
}