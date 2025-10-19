#pragma once
#ifndef CONFIG_FILE
#define CONFIG_FILE F("/config.txt")
#endif
#include <WString.h>
namespace config {
    enum eSetType {
        timezone,
        timeserver,
        ip,
        mask,
        gw,
        vol,
        empty,
        lasts,
        uname,
        passw,
        ssid,
        wifip,
        dstm1,
        dstm2,
        mqtts,
        mqtto,
        mqttu,
        mqttp,
        dns, 
        wuStationID,
        wuApiKey,
        geocode,
        unitss,

        mqbfd, //binFeed = addNewFeed(F("boilerfeeds.bin"));
        mqbrh,//boilerRoomHumidity = addNewFeed(F("boilerfeeds.boilerroomhumidity"));
        mqbrt,//boilerRoomTemp = addNewFeed(F("boilerfeeds.boilerroomtemp"));
        mqcsk,//consumedSinceLastFeedKg = addNewFeed(F("boilerfeeds.consumedsincelastfeedkg"));
        mqcss,//consumedSinceLastFeedS = addNewFeed(F("boilerfeeds.consumedsincelastfeeds"));
        mqtm1,//temp1 = addNewFeed(F("boilerfeeds.temp1"));
        mqtm2,//temp2 = addNewFeed(F("boilerfeeds.temp2"));
        mqotm,//outdoorTemperature=addNewFeed(F("boilerfeeds.outdoortemperature"));

        es_last_enum //this must stay at the end of the enum!
    };
    enum eFieldset {
        fs_hidden,
        fs_datetime,
        fs_ip,
        fs_coalbin,
        fs_system,
        fs_units,
        fs_mqtt,
        fs_last_enum
    };
    enum eInputType {
        input,
        select,
        passwd,
        none,
        ei_last_enum
    };
    enum eTempUnit {
        celsius,
        farenheit
    };
    enum eWeightUnit {
        kg,
        lb
    };
    struct setting {
        const char *name;
        eSetType code;
        String value;
        eFieldset fieldset;
        eInputType object;
        const char *unit;
    };
    extern setting settings[eSetType::es_last_enum];
    String getValue(const config::eSetType &code);
    bool setValue(const eSetType &code, const String &value);
    bool setValueStr(const String &code, const String &value);
    String getSettingName(const eSetType &setting);
    String getSettingTypeStr(const eSetType &setting);
    bool readFile();
    bool writeFile();
    void setup();
    void sendXmlToHttp(eFieldset fieldset);
    bool createSetting(const char*name,eSetType code,const String &value,eFieldset fieldset,eInputType object,const char* unit="");
    String tempUnitStr();
    String weightUnitStr();
    eTempUnit tempUnit();
    eWeightUnit weightUnit();
};