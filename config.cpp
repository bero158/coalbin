#include "config.h"
#include "webserver.h"
#include <string.h>
#include <SPI.h>
#include <FS.h>
#include "xml.h"
//#define DEG "\xF8"
//#define DEG "&deg;"
#define DEG "\xC2\xB0"
#define ENUMSTR(arr,enKind,en) arr[enKind::en]=#en
#define ENUMSTR2(arr,enKind,en,text) arr[enKind::en]=#text
namespace config {
    
    const char *setInputType[eInputType::ei_last_enum];
    const char *fieldSetText[eFieldset::fs_last_enum];
    const char *setTypeText[eSetType::es_last_enum];
    setting settings[eSetType::es_last_enum];
    
    void setup() {

        ENUMSTR2(fieldSetText,eFieldset,fs_hidden,);//empty fieldset = invisible 
        ENUMSTR2(fieldSetText,eFieldset,fs_datetime,Date and Time);
        ENUMSTR2(fieldSetText,eFieldset,fs_ip,IP settings);
        ENUMSTR2(fieldSetText,eFieldset,fs_coalbin,Coal Bin Params);
        ENUMSTR2(fieldSetText,eFieldset,fs_system,System);
        ENUMSTR2(fieldSetText,eFieldset,fs_units,Units);

        ENUMSTR(setInputType,eInputType,input);
        ENUMSTR(setInputType,eInputType,select);
        ENUMSTR(setInputType,eInputType,passwd);
        ENUMSTR2(setInputType,eInputType,none,);
        ENUMSTR(setTypeText,eSetType,timezone);
        ENUMSTR(setTypeText,eSetType,timeserver);
        ENUMSTR(setTypeText,eSetType,ip);
        ENUMSTR(setTypeText,eSetType,mask);
        ENUMSTR(setTypeText,eSetType,gw);
        ENUMSTR(setTypeText,eSetType,vol);
        ENUMSTR(setTypeText,eSetType,empty);
        ENUMSTR(setTypeText,eSetType,lasts);
        ENUMSTR(setTypeText,eSetType,uname);
        ENUMSTR(setTypeText,eSetType,passw);
        ENUMSTR(setTypeText,eSetType,ssid);
        ENUMSTR(setTypeText,eSetType,wifip);
        ENUMSTR(setTypeText,eSetType,dstm1);
        ENUMSTR(setTypeText,eSetType,dstm2);
        ENUMSTR(setTypeText,eSetType,mqtts);
        ENUMSTR(setTypeText,eSetType,mqtto);
        ENUMSTR(setTypeText,eSetType,mqttu);
        ENUMSTR(setTypeText,eSetType,mqttp);
        ENUMSTR(setTypeText,eSetType,dns);
        ENUMSTR(setTypeText,eSetType,wuStationID);
        ENUMSTR(setTypeText,eSetType,wuApiKey);
        ENUMSTR(setTypeText,eSetType,geocode);
        ENUMSTR(setTypeText,eSetType,unitss);

        ENUMSTR(setTypeText,eSetType,mqbfd);
        ENUMSTR(setTypeText,eSetType,mqbrh);
        ENUMSTR(setTypeText,eSetType,mqbrt);
        ENUMSTR(setTypeText,eSetType,mqcsk);
        ENUMSTR(setTypeText,eSetType,mqcss);
        ENUMSTR(setTypeText,eSetType,mqtm1);
        ENUMSTR(setTypeText,eSetType,mqtm2);
        ENUMSTR(setTypeText,eSetType,mqotm);


        //values must stay on heap!
        //new setting has to be added into setting_type enum too!
        createSetting("Time Zone",eSetType::timezone,"1",eFieldset::fs_datetime,eInputType::input);
        createSetting("Time Server",eSetType::timeserver,"132.163.96.1",eFieldset::fs_datetime,eInputType::select);
        createSetting("IP Address",eSetType::ip,emptyString,eFieldset::fs_ip,eInputType::input);
        createSetting("Subnet Mask",eSetType::mask,emptyString,eFieldset::fs_ip,eInputType::input);
        createSetting("Default Gateway",eSetType::gw,emptyString,eFieldset::fs_ip,eInputType::input);
        createSetting("DNS",eSetType::dns,emptyString,eFieldset::fs_ip,eInputType::input);
        createSetting("Volume",eSetType::vol,"300",eFieldset::fs_coalbin,eInputType::input,"kg");      
        createSetting("Time to Empty",eSetType::empty,emptyString,eFieldset::fs_coalbin,eInputType::input,"s");      
        createSetting("Last Stocking",eSetType::lasts,emptyString,eFieldset::fs_coalbin,eInputType::input);      
        createSetting("User Name",eSetType::uname,emptyString,eFieldset::fs_system,eInputType::input);      
        createSetting("Password",eSetType::passw,emptyString,eFieldset::fs_system,eInputType::input);      
        createSetting("Units",eSetType::unitss,"metric",eFieldset::fs_units,eInputType::select);   
        createSetting("SSID",eSetType::ssid,emptyString,eFieldset::fs_ip,eInputType::input); 
        createSetting("WiFi Password",eSetType::wifip,emptyString,eFieldset::fs_ip,eInputType::passwd); 

        createSetting("MQTT Server",eSetType::mqtts,emptyString,eFieldset::fs_mqtt,eInputType::input); 
        createSetting("MQTT Server Port",eSetType::mqtto,emptyString,eFieldset::fs_mqtt,eInputType::input); 
        createSetting("MQTT User Name",eSetType::mqttu,emptyString,eFieldset::fs_mqtt,eInputType::input); 
        createSetting("MQTT Password",eSetType::mqttp,emptyString,eFieldset::fs_mqtt,eInputType::passwd); 

        createSetting("Thermometter 1",eSetType::dstm1,emptyString,eFieldset::fs_coalbin,eInputType::input); 
        createSetting("Thermometter 2",eSetType::dstm2,emptyString,eFieldset::fs_coalbin,eInputType::input); 
        createSetting("WU Station ID",eSetType::wuStationID,emptyString,eFieldset::fs_system,eInputType::input); 
        createSetting("WU API Key",eSetType::wuApiKey,emptyString,eFieldset::fs_system,eInputType::input); 
        createSetting("Google Geo Code",eSetType::geocode,emptyString,eFieldset::fs_system,eInputType::input); 

        createSetting("Feed",eSetType::mqbfd,"boilerfeeds.bin",eFieldset::fs_mqtt,eInputType::input); 
        createSetting("Boilerroom Humidity",eSetType::mqbrh,"boilerfeeds.boilerroomhumidity",eFieldset::fs_mqtt,eInputType::input); 
        createSetting("Boilerroom Temp",eSetType::mqbrt,"boilerfeeds.boilerroomtemp",eFieldset::fs_mqtt,eInputType::input); 
        createSetting("Consumed SinceLast Feed (weight)",eSetType::mqcsk,"boilerfeeds.consumedsincelastfeedkg",eFieldset::fs_mqtt,eInputType::input); 
        createSetting("consumed SinceLast Feed (s)",eSetType::mqcss,"boilerfeeds.consumedsincelastfeeds",eFieldset::fs_mqtt,eInputType::input); 
        createSetting("Thermometter 1",eSetType::mqtm1,"boilerfeeds.temp1",eFieldset::fs_mqtt,eInputType::input); 
        createSetting("Thermometter 2",eSetType::mqtm2,"boilerfeeds.temp2",eFieldset::fs_mqtt,eInputType::input); 
        createSetting("Outdoor Temperature",eSetType::mqotm,"boilerfeeds.outdoortemperature",eFieldset::fs_mqtt,eInputType::input); 
    }
    bool code2setType(const String &code,eSetType &out) {
        for (int i=0;i<eSetType::es_last_enum;i++) if (code==setTypeText[i]) {
            out=(eSetType) i;
            return true;
            }
        return false; //not found

    }
    String tempUnitStr() {
        return (tempUnit()==eTempUnit::celsius)? DEG "C":DEG "F";
    }
    String weightUnitStr() {
        return (weightUnit()==eWeightUnit::kg)? "kg":"lb";
    }
    eTempUnit tempUnit() {
        if (getValue(config::eSetType::unitss)=="metric") return eTempUnit::celsius;
        return eTempUnit::farenheit;
    }
    eWeightUnit weightUnit() {
        if (getValue(config::eSetType::unitss)=="metric") return eWeightUnit::kg;
        return eWeightUnit::lb;
    }
    bool createSetting(const char*name,eSetType code,const String &value,eFieldset fieldset,eInputType object,const char* unit) {
        if (code>=eSetType::es_last_enum) return false;
        settings[code].name=name;
        settings[code].code=code;
        settings[code].value=value;
        settings[code].fieldset=fieldset;
        settings[code].object=object;
        settings[code].unit=unit;
        return true;
    }
    bool setValue(const eSetType &code, const String &value) {
        if (code>=eSetType::es_last_enum) return false;
        settings[code].value=value;
        return true;
    }
    bool setValueStr(const String &codeStr, const String &value) {
        eSetType code;
        if( code2setType(codeStr.c_str(),code)) return setValue(code,value);
        return false;
    }
    setting getSetting(const eSetType &setting) {
        return settings[setting];
    }
    String getSettingName(const eSetType &setting) {
        return getSetting(setting).name;
    }
    String getSettingTypeStr(const eSetType &setting) {
        return setTypeText[setting];
    }
    String getValue(const config::eSetType &code) {
        return getSetting(code).value;
    }
    bool readFile() {
        File file=SPIFFS.open(CONFIG_FILE,"r");
        if (!file) return false;
        String line;
        while (file.available()) {
            line = file.readStringUntil('\n');
            int index=line.indexOf("\t");
            if (index >= 0) {
                eSetType code;
                if (code2setType(line.substring(0,index).c_str(),code)) setValue(code,line.substring(index+1));
            }
        }
        file.close();
        return true;
    }
    bool writeFile() {
          File file=SPIFFS.open(CONFIG_FILE,"w");
        if (!file) return false;
        for (int n=0;n<eSetType::es_last_enum;n++) {
            setting set=getSetting((eSetType)n);
            file.printf("%s\t%s\n",setTypeText[set.code],set.value.c_str());
        }
        file.close();
        return true;
    }
    
    void set2Xml(const setting &set, String &xmlBuffer) {
        xmlBuffer+=xml::xmlTag(F("name"),set.name);
        xmlBuffer+=xml::xmlTag(F("code"),setTypeText[set.code]);
        xmlBuffer+=xml::xmlTag(F("value"),set.value);
        xmlBuffer+=xml::xmlTag(F("fieldset"),fieldSetText[set.fieldset]);
        xmlBuffer+=xml::xmlTag(F("object"),setInputType[set.object]);
        xmlBuffer+=xml::xmlTag(F("unit"),set.unit);
    }

    void sendXmlToHttp(eFieldset fieldset) {
        int row;
        setting set;
        for (int n=0;n<eSetType::es_last_enum;n++) {
            set=getSetting((eSetType)n);
            if (set.fieldset==fieldset) {
                row=n+1;
                String xmlBuffer=xml::xmlTag("row",false,(String("id=\"")+row+"\"").c_str());
                set2Xml(set,xmlBuffer);
                xmlBuffer+=xml::xmlTag("row",true);
                webserver::sendContent(xmlBuffer);
            }
        }
    }
}