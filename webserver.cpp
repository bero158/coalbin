
//#define FILE_BUFFER_SIZE 512
#define FILE_BUFFER_SIZE 2048
#include "settings.h"
#include "timesync.h"
#include "database.h"
#include "dataprocessing.h"
#include <ESP8266WebServer.h>
#include <ESP8266HTTPUpdateServer.h>
#include "wifi.h"
#include "version.h"
#include "sensors.h"
#include "webserver.h"
#include "xml.h"
#include <SPI.h>
#include <FS.h>
#include "config.h"
#include "system.h"
#include "weatherunderground.h"
#include "eventlog.h"
#define CONTENT_HTML 1
#define CONTENT_XML 2
#define CONTENT_XSL 3
#define CONTENT_JS 4
#define CONTENT_BIN 5
#define CONTENT_CSS 6
#define CONTENT_ICO 7
#define CONTENT_CSV 8
#define CONTENT_SVG 9

namespace webserver {
    ESP8266WebServer server(WEBSERVER_PORT);
    #ifdef ENABLE_OTA
        ESP8266HTTPUpdateServer serverUpdater;
    #endif
    bool sendFile(const char *filename,int content=CONTENT_HTML,bool checkAuth=true);

    bool handleByExt();
    void handleClearLog();
    void httpStop();
    bool handleByExt(const String uri);
    boolean authentication();
    void handleStoreConfig();
    void handleUpdateTime();
    void sendHttpHeader(int content=CONTENT_HTML,const String fname=emptyString,size_t fileSize=0);
    void redirectHome();
    void handleForgetWifi();
    void handleConfigureXml();
    void handleBackupConfig();
    void handleConsumptionXml();
    void handleFillUpsXml();
    void handleActualDataXml();
    void handleConsumptionPerDayXml();
    void handleeUploadConfigRestoreFileData();
    void uploadFileData(String filename,String dirname);
    void handleUploadHtmlFileData();
    void handleUploadFile();
    void handleLogXml();
    void handleRestart();
    void handleConsumptionCsv();
    void handleFillUpsCsv();
    void handleLogCsv();
    void handleCleardb();
    void handleGetNtp();
    bool handleFileType(int content,String uri);
    void handleOther();
    void handleDailyConsumptionCsv();
    String xmlHeader(String stylesheet=emptyString) {
        String out=F("<?xml version=\"1.0\" encoding=\"UTF-8\"?>");
        if (stylesheet!=emptyString) {
            out +=F("<?xml-stylesheet type=\"text/xsl\" href=\"");
            out +=stylesheet;
            out +="\"?>";
        }
        return out;
        
    }
    void setup() {
        LOG_DEBUG(F("webserver setup - start"));
        server.begin();
    //    server.on("/", handleHtml);
        server.on("/forgetwifi", handleForgetWifi);
        server.on("/getntp", handleGetNtp);
        server.on("/storecfg", handleStoreConfig);
        server.on("/backupdb", handleBackupConfig);
        server.on("/configure.xml", handleConfigureXml);
        server.on("/consumption.xml", handleConsumptionXml);
        server.on("/consumptionpd.xml", handleConsumptionPerDayXml);
        server.on("/consumptionpd.csv", handleDailyConsumptionCsv);
        server.on("/fillups.csv", handleFillUpsCsv);
        server.on("/consumption.csv", handleConsumptionCsv);
        server.on("/fillups.xml", handleFillUpsXml);
        server.on("/actualdata.xml", handleActualDataXml);        
        server.on("/restoredb", HTTP_POST,handleUploadFile,handleeUploadConfigRestoreFileData);
        server.on("/storehtmlfile", HTTP_POST,handleUploadFile,handleUploadHtmlFileData);
        server.on("/updatetime",handleUpdateTime);
        server.on("/log.xml",handleLogXml);
        server.on("/log.csv",handleLogCsv);
        server.on("/clearlog",handleClearLog);
        server.on("/restart",handleRestart);
        server.on("/cleardb",handleCleardb);
        server.onNotFound(handleOther);
        #ifdef ENABLE_OTA
            serverUpdater.setup(&server, "/updatefw", "OTA", String(OTA_Password));//www_password);
        #endif
        LOG_DEBUG(F("webserver setup - end"));
    }
    void handleLogXml() {
        String xml=xmlHeader(F("log.xsl"));
        if (!authentication()) {
            return server.requestAuthentication();
        }
        xml+=F("<logs>");
        server.sendContent(xml);
        eventLog::logXml();
        xml=F("</logs>");
        server.sendContent(xml);
        httpStop();
    }
    void handleFillUpsXml() {
        String xml=xmlHeader(F("fillups.xsl"));
        if (!authentication()) {
            return server.requestAuthentication();
        }
        xml+=F("<fillups>");
        server.sendContent(xml);
        Database::fillUpsXml();
        xml=F("</fillups>");
        server.sendContent(xml);
        httpStop();
    }
    void handleBackupConfig() {
        sendFile(String(CONFIG_FILE).c_str(),CONTENT_BIN);
    }
    void httpStop() {
        server.sendContent(emptyString);
        server.client().stop();        
    }
    void update() {
        server.handleClient();
    }
    bool handleByExt() {
        String uri=server.uri();
        return handleByExt(uri);
    }
    bool handleByExt(String uri) {
        uri.trim();
        if (uri.endsWith(".html") || uri=="/") {
            return handleFileType(CONTENT_HTML,uri);
        }
        if (uri.endsWith(".xsl")) {
            return handleFileType(CONTENT_XSL,uri);
        }
        if (uri.endsWith(".css")) {
            return handleFileType(CONTENT_CSS,uri);
        }
        if (uri.endsWith(".js")) {
            return handleFileType(CONTENT_JS,uri);
        }
        if (uri.endsWith(".ico")) {
            return handleFileType(CONTENT_ICO,uri);
        }
         if (uri.endsWith(".svg")) {
            return handleFileType(CONTENT_SVG,uri);
        }
        return false;
    }
    bool handleFileType(int content,String uri) {
        if (uri=="/" && content==CONTENT_HTML) uri=F("/index.html");
        String fileName=DIR_SEPARATOR HTML_FOLDER +uri;
        bool authReq=true;
        switch (content) {
            case CONTENT_CSS:
            case CONTENT_JS:
            case CONTENT_ICO:
            case CONTENT_SVG:
            authReq=false;
        }
        return sendFile(fileName.c_str(),content,authReq);
    }
      
     
 
     void handleConsumptionXml(){
        if (!authentication()) {
            return server.requestAuthentication();
        }
        String xml=xmlHeader(F("consumption.xsl"));
        xml+=F("<feeds>");
        server.sendContent(xml);
        Database::feedXml();
        xml=F("</feeds>");
        server.sendContent(xml);
        httpStop();
     }
      void handleConsumptionPerDayXml(){
        if (!authentication()) {
            return server.requestAuthentication();
        }
        String xml=xmlHeader(F("consumptionpd.xsl"));
        xml+=F("<feedpd>");
        server.sendContent(xml);
        Database::feedPerDayXml();
        xml=F("</feedpd>");
        server.sendContent(xml);
        httpStop();
     }
     void handleActualDataXml() {
          if (!authentication()) {
            return server.requestAuthentication();
        }
        sendHttpHeader(CONTENT_XML);
        String xml=xmlHeader(F("actual.xsl"));
        xml+="<root>";
        server.sendContent(xml);
        xml=F("<row id=\"1\"><text>Time</text><code>now</code><value>");
        xml+=timesync::TimeManager::now();
        xml+=F("</value><object>stime</object></row>");
        server.sendContent(xml);
        float brTemp=dataprocessing::boilerRoomTemperature();
        if (!isnan(brTemp)) {
            xml=F("<row id=\"2\"><text>Boiler Room Temperature</text><unit>");
            xml+=config::tempUnitStr();
            xml+=F("</unit><code>brtem</code><value>");
            xml+=String(brTemp,2);
            xml+=F("</value><object>text</object></row>");
            server.sendContent(xml);
        }
        float outTemp=dataprocessing::outdoorTemperature();
        if (!isnan(outTemp)) {
            xml=F("<row id=\"2\"><text>Outdoor Temperature</text><unit>");
            xml+=config::tempUnitStr();
            xml+=F("</unit><code>outem</code><value>");
            xml+=String(outTemp,2);
            xml+=F("</value><object>text</object></row>");
            server.sendContent(xml);
        }
        //DS thermometters outputs
        for (unsigned int n=0;n<sensors::dsCount;n++) {
            float dsTemp=dataprocessing::sensor(n);
            if (!isnan(dsTemp)) {
                String themomName;
                switch (n) {
                    case 0:
                        themomName=config::getValue(config::eSetType::dstm1);
                        break;
                    case 1:
                        themomName=config::getValue(config::eSetType::dstm2);
                        break;
                }
                if (themomName == emptyString) {
                    themomName=String("T")+String(n+1);
                }
                xml=xml::xmlTag("row",
                xml::xmlTag("text",themomName)+
                xml::xmlTag("unit",config::tempUnitStr())+
                xml::xmlTag("code",String("dstm")+String(n+1))+
                xml::xmlTag("value",String(dsTemp))+
                xml::xmlTag("object","text")
                );
                server.sendContent(xml);
            }
        }

        float brHumidity=dataprocessing::boilerRoomHumidty();
        if (!isnan(brHumidity)) {
            xml=F("<row id=\"3\"><text>Boiler Room Humidity</text><unit>%</unit><code>brhum</code><value>");
            xml+=brHumidity;
            xml+=F("</value><object>text</object></row>");
            server.sendContent(xml);
        }
        time_t lastFeeding=dataprocessing::timeOfLastFeed();
        time_t lastFillUp=dataprocessing::timeOfLastFillUp();
        if (lastFillUp) {
            xml=F("<row id=\"5\"><text>Last Fill Up</text><code>tolfu</code><value>");
            xml+=lastFillUp;
            xml+=F("</value><object>stime</object></row>");
            server.sendContent(xml);
        }
        if (lastFeeding) {
            xml=F("<row ><text>Last Feeding</text><code>tolfe</code><value>");
            xml+=lastFeeding;
            xml+=F("</value><object>stime</object></row>");
            server.sendContent(xml);
        }
        
        if (lastFeeding && lastFillUp) {
            xml=F("<row ><text>Consumed Since Last Fill Up</text><unit>s</unit><code>cslfu</code><value>");
            xml+=dataprocessing::consumedSinceLastFillUpS();
            xml+=F("</value><object>text</object></row>");
            server.sendContent(xml);    
            xml=F("<row ><text>Consumed Since Last Fill Up</text><unit>");
            xml+=config::weightUnitStr();
            xml+=F("</unit><code>cslfw</code><value>");
            xml+=dataprocessing::consumedSinceLastFillUpWeight();
            xml+=F("</value><object>text</object></row>");
            server.sendContent(xml);      
        }
        int actualBinPerc=dataprocessing::actualBinPerc();
        xml=F("<row ><text>Bin</text><unit>%</unit><code>bfulp</code><value>");
        xml+=actualBinPerc;
        xml+=F("</value><object>text</object></row>");
        server.sendContent(xml);    
        xml=F("<row ><text>Feeding</text><code>feedg</code><value>");
        xml+=dataprocessing::feeding()? "On":"Off";
        xml+=F("</value><object>text</object></row>");
        server.sendContent(xml);    
        
        xml=F("</root>");
        server.sendContent(xml);
        httpStop();       

    }
     void handleConfigureXml() {
          if (!authentication()) {
            return server.requestAuthentication();
        }
        bool rtcExists=timesync::TimeManager::rtcExists();
        time_t now=timesync::TimeManager::now();
        sendHttpHeader(CONTENT_XML);
        String xml=xmlHeader(F("configure.xsl"));
            //------ info starts here ----------
        xml+=F("<root><info>"
            "<fieldset text=\"System information\" id=\"systs\">"
            "<row id=\"1\">"
            "<text>Build Time</text>"
            "<code>btime</code><value>");
            xml+=timesync::TimeManager::buildTime();
        xml+=F("</value><object>stime</object></row>"
            "<row id=\"2\">"
            "<text>Version</text>"
            "<code>fwver</code><value>");
            xml+=VERSION;
        xml+=F("</value><object>text</object></row>");
        server.sendContent(xml);
        xml=F("<row>"
            "<text>Started at</text>"
            "<code>start</code><value>");
        xml+=String(timesync::TimeManager::started());
        xml+=F("</value><object>stime</object></row>");
        xml+=F("<row>"
            "<text>Actual Time</text>"
            "<code>now</code><value>");
        xml+=now;
        xml+=F("</value><object>stime</object></row>");
        xml+=F("<row>"
            "<text>RTC</text>"
            "<code>rtc</code><value>");
        xml+=(rtcExists)? F("Available"):F("Not Available");
        xml+=F("</value><object>text</object></row>");

        if (rtcExists) {
            xml+=F("<row>"
                "<text>RTC Temperature</text>"
                "<code>rtct</code><value>");
            xml+=(config::tempUnit()==config::eTempUnit::farenheit)? sensors::toFahrenheit(timesync::TimeManager::rtcTemperature()):timesync::TimeManager::rtcTemperature();
            xml+=F("</value><object>text</object><unit>");
            xml+=config::tempUnitStr();
            xml+=F("</unit></row>");
            xml+=F("<row>"
                "<text>RTC Battery</text>"
                "<code>rtcb</code><value>");
            xml+=(timesync::TimeManager::rtcLostPower())? "Lost Power":"OK";
            xml+=F("</value><object>text</object></row>");
            xml+=F("<row>"
                "<text>RTC Time</text>"
                "<code>rtcd</code><value>");
            xml+=String(timesync::TimeManager::getRtcTime());
            xml+=F("</value><object>text</object></row>");
        }
        server.sendContent(xml);
        
        
        xml=F("<row>"
            "<text>WiFi Signal (RSSI)</text>"
            "<code>rssi</code><value>");
        xml+=WifiHelper::getWifiQuality();
        xml+=F("</value><object>text</object><unit>%</unit></row>");
        xml+=F("<row><text>SSID</text><code>issid</code><value>");
        xml+=WiFi.SSID();
        xml+=F("</value><object>text</object></row>");
        server.sendContent(xml);
        xml=F("<row><text>Hostname</text><code>hname</code><value>");
        xml+=WifiHelper::getHostName();
        xml+=F("</value><object>text</object></row>");
        server.sendContent(xml);
        xml=F("<row><text>IP</text><code>iip</code><value>");
        xml+=WiFi.localIP().toString();
        xml+=F("</value><object>text</object></row>");
        server.sendContent(xml);
        xml=F("<row><text>GW</text><code>igw</code><value>");
        xml+=WiFi.gatewayIP().toString();
        xml+=F("</value><object>text</object></row>");
        server.sendContent(xml);
        xml=F("<row><text>Mask</text><code>igw</code><value>");
        xml+=WiFi.subnetMask().toString();
        xml+=F("</value><object>text</object></row>");
        server.sendContent(xml);
        xml=F("<row><text>DNS</text><code>igw</code><value>");
        xml+=WiFi.dnsIP().toString();
        xml+=F("</value><object>text</object></row>");
        server.sendContent(xml);
        FSInfo i;
        if (SPIFFS.info(i)) {
            xml=F("<row><text>Empty Space</text><code>fses</code><value>");
            xml+=String((i.totalBytes - i.usedBytes)/1024^2);
            xml+=F("</value><object>text</object><unit>MB</unit></row>");
            server.sendContent(xml);
        };
        #ifdef ENABLE_WEATHERUNDERGROUND
            xml=F("<row><text>Actual WU Station</text><code>wuast</code><value>");
            xml+=weatherUnderground::nearestStation();
            xml+=F("</value><object>text</object></row>");
        #endif
        xml+=F("</fieldset></info>");
        server.sendContent(xml);
        //------ settings starts here ----------
        server.sendContent(F("<settings><fieldset text=\"Date and Time\" id=\"dates\">"));
        config::sendXmlToHttp(config::eFieldset::fs_datetime);
        xml=F("<row><name>Actual Time</name><code>nows</code><value>");
        xml+=now;
        xml+=F("</value><object>stime</object></row></fieldset>");
        server.sendContent(xml);
        server.sendContent(F("<fieldset text=\"Static IP settings\" id=\"sips\">"));
        config::sendXmlToHttp(config::eFieldset::fs_ip);
        server.sendContent(F("</fieldset>"));
        server.sendContent(F("<fieldset text=\"Coal Bin Params\" id=\"cbses\">"));
        xml=xml::xmlTag(F("consumed"),String(dataprocessing::consumedSinceLastFillUpS()));
        server.sendContent(xml);
        config::sendXmlToHttp(config::eFieldset::fs_coalbin);
        server.sendContent(F("</fieldset>"));
        server.sendContent(F("<fieldset text=\"Units\" id=\"units\">"));
        config::sendXmlToHttp(config::eFieldset::fs_units);
        server.sendContent(F("</fieldset>"));
        server.sendContent(F("<fieldset text=\"MQTT\" id=\"mqtt\">"));
        config::sendXmlToHttp(config::eFieldset::fs_mqtt);
        server.sendContent(F("</fieldset>"));
        server.sendContent(F("<fieldset text=\"System\" id=\"systs\">"));
        config::sendXmlToHttp(config::eFieldset::fs_system);
        server.sendContent(F("</fieldset></settings></root>"));
       httpStop();
     };
     bool sendFile(const char *filename,int content, bool checkAuth) {
        size_t readSize;
        LOG_DEBUG(String(F("Sending: "))+filename);
        File file = SPIFFS.open(filename, "r");
        if (!file) {
            eventLog::log(String(F("Not Found! - "))+String(filename),eventLog::logLevel::warning);
            return false;
            }
        if (checkAuth)
        if (!authentication()) {
            server.requestAuthentication();
            return false;
        }
        sendHttpHeader(content,String(filename),file.size());
        char *buffer=(char *)malloc(FILE_BUFFER_SIZE);
        if (!buffer) return false;

        while((readSize=file.readBytes(buffer,FILE_BUFFER_SIZE))) {
            server.sendContent_P(buffer,readSize);
        }
        file.close();
        free(buffer);
        server.client().stop();
        return true;
    }
   
boolean authentication() {
      String username=config::getValue(config::eSetType::uname);
      if (username!=emptyString) {
          String passw=config::getValue(config::eSetType::passw);
        return server.authenticate(username.c_str(), passw.c_str());
  }
  return true; // Authentication is not required
}
void redirectHome() {
  // Send them back to the Root Directory
  server.sendHeader(F("Location"), String("/"), true);
  server.sendHeader(F("Cache-Control"), F("no-cache, no-store"));
  server.sendHeader(F("Pragma"), F("no-cache"));
  server.sendHeader(F("Expires"), "-1");
  server.send(404, F("text/plain"), emptyString);
  server.client().stop();
}

bool writeArgToSettings(String codeName) {
    codeName.trim();
    codeName=codeName.substring(0,32);//simple security
    String value=server.arg(codeName);
    value.trim();
    value=value.substring(0,128);//simple security
    return config::setValueStr(codeName,value);
}
void handleUpdateTime() {
    if (!authentication()) {
    return server.requestAuthentication();
  }
  time_t new_time=server.arg(F("unows")).toInt();
  timesync::TimeManager::setTime(new_time);
  timesync::TimesyncRtc::setTime(new_time);
   handleConfigureXml();
}
void handleStoreConfig() {
  if (!authentication()) {
    return server.requestAuthentication();
  }
    int args=server.args();
    for (int n=0;n<args;n++) {
        writeArgToSettings(server.argName(n));
    }
    config::writeFile();
    handleConfigureXml();
}
void handleForgetWifi() {
  if (!authentication()) {
    return server.requestAuthentication();
  }
  //WiFiManager
  //Local intialization. Once its business is done, there is no need to keep it around
  redirectHome();
  WifiHelper::forgetWiFi();
  
}

    void sendHttpHeader(int content,const String fname,size_t fileSize) {
        String contentStr;
        
        
        if (fileSize) {
            server.setContentLength(fileSize);
            }
        else
            server.setContentLength(CONTENT_LENGTH_UNKNOWN);    
        switch(content) {
            case CONTENT_CSS:
                server.sendHeader(F("Expires"), "604800");
                server.sendHeader(F("Cache-Control"), F("public, max-age=604800"));
                server.sendHeader(F("Last-Modified"), timesync::TimeManager::webTimeB());
                server.send(200,"text/css",emptyString);
                break;
            case CONTENT_BIN:
                server.sendHeader(F("Expires"), "-1");
                server.sendHeader(F("Cache-Control"), F("no-cache, no-store"));
                if (fname!=emptyString) {
                    String webFileName=fname;
                    if (webFileName.startsWith("/")) webFileName=webFileName.substring(1);
                    server.sendHeader(F("Content-Disposition: attachment; filename"),webFileName);
                }
                server.send(200,F("application/octet-stream"),emptyString);
                break;
            case CONTENT_JS:
                server.sendHeader(F("Expires"), "604800");
                server.sendHeader(F("Cache-Control"), F("public, max-age=604800"));
                server.sendHeader(F("Last-Modified"), timesync::TimeManager::webTimeB());
                server.send(200,"application/javascript",emptyString);
                break;
            case CONTENT_XML:
                server.sendHeader(F("Expires"), "-1");
                server.sendHeader(F("Cache-Control"), F("no-cache, no-store"));
                server.sendHeader(F("Pragma"), F("no-cache"));
                server.send(200,"application/xhtml+xml",emptyString);
                break;
            case CONTENT_XSL:
                server.sendHeader(F("Expires"), "604800");
                server.sendHeader(F("Cache-Control"), F("public, max-age=604800"));
                server.sendHeader(F("Last-Modified"), timesync::TimeManager::webTimeB());
                server.send(200,"application/xhtml+xml",emptyString);
                break; 
            case CONTENT_ICO:
                server.sendHeader(F("Expires"), "604800");
                server.sendHeader(F("Cache-Control"), F("public, max-age=604800"));
                server.sendHeader(F("Last-Modified"), timesync::TimeManager::webTimeB());
                server.send(200,F("image/x-icon"),emptyString);
                break;
            case CONTENT_SVG:
                server.sendHeader(F("Expires"), "604800");
                server.sendHeader(F("Cache-Control"), F("public, max-age=604800"));
                server.sendHeader(F("Last-Modified"), timesync::TimeManager::webTimeB());
                server.send(200,F("image/svg+xml"),emptyString);
                break;
            case CONTENT_CSV:
                server.sendHeader(F("Expires"), "-1");
                server.sendHeader(F("Cache-Control"), F("no-cache, no-store"));
                server.send(200,F("text/csv"),emptyString);
                break;
            default: //CONTENT_HTML:
                server.sendHeader(F("Expires"), "-1");
                server.sendHeader(F("Cache-Control"), F("no-cache, no-store"));
                server.sendHeader(F("Pragma"), F("no-cache"));
                server.send(200,"text/html",emptyString);
                break;
        }
    }
    void handleUploadFile() {
        server.sendHeader("Connection", "close");
        server.sendHeader("Access-Control-Allow-Origin", "*");
        server.send(200, "text/plain", (Update.hasError()) ? "FAIL" : "OK");
    }  
    
    void handleUploadHtmlFileData() {
        uploadFileData(emptyString,HTML_FOLDER);
    }
    void handleeUploadConfigRestoreFileData(){ // restore configuration
        uploadFileData(CONFIG_FILE,emptyString);
        //re-read the file
        config::readFile();
    }
    File UploadFile; 
    void uploadFileData(String filename,String dirname){ // upload a new file to the Filing system
    
        HTTPUpload& uploadfile = server.upload(); // See https://github.com/esp8266/Arduino/tree/master/libraries/ESP8266WebServer/srcv
                                                // For further information on 'status' structure, there are other reasons such as a failed transfer that could be used
        if(uploadfile.status == UPLOAD_FILE_START)
        {
            if (filename==emptyString) filename=uploadfile.filename;
            if(!filename.startsWith(DIR_SEPARATOR)) filename = DIR_SEPARATOR+filename;
            if (dirname.length()>0) {
                if(!dirname.startsWith(DIR_SEPARATOR)) dirname = DIR_SEPARATOR+dirname;
                filename = dirname + filename;
            }
            if(SPIFFS.exists(filename))
                if (!SPIFFS.remove(filename)) LOG_ERR(String(F("Remove file failed - "))+filename);                         // Remove a previous version, otherwise data is appended the file again
            UploadFile = SPIFFS.open(filename, "w");  // Open the file for writing in SPIFFS (create it, if doesn't exist)
            if (!UploadFile) LOG_ERR("Upload file failed open");   
        }
        else if (uploadfile.status == UPLOAD_FILE_WRITE)
        {
            if(UploadFile) UploadFile.write(uploadfile.buf, uploadfile.currentSize); // Write the received bytes to the file
        } 
        else if (uploadfile.status == UPLOAD_FILE_END)
        {
            if(UploadFile)          // If the file was successfully created
            { 
                String webpage;                                   
                UploadFile.close();   // Close the file again
                webpage = emptyString;
                //append_page_header();
                webpage += F("<h3>File was successfully uploaded</h3>"); 
                webpage += F("<h2>Uploaded File Name: "); 
                webpage += uploadfile.filename+" ";
                webpage += filename+"</h2>";
                webpage += F("<h2>File Size: "); 
                webpage += String(uploadfile.totalSize) + "</h2><br>"; 
                //append_page_footer();
                server.send(200,"text/html",webpage);
            } 
            else
            {
                server.send(200,"text/html",F("Couldn't upload file"));
            }
        }
    }
    void handleRestart() {
            handleByExt(F("/restart.html"));
            cbinsystem::restart(F("Web Request"));
    }
    void handleConsumptionCsv(){
        sendHttpHeader(CONTENT_CSV);
        server.sendContent(F("\"time\";\"consumed s\";\"consumed kg\"\r\n"));
        Database::feedCsv();
        httpStop();
    }
    void handleDailyConsumptionCsv(){
        sendHttpHeader(CONTENT_CSV);
        server.sendContent(F("\"time\";\"consumed s\";\"Avg. Temp\";\"consumed kg\"\r\n"));
        Database::dailyFeedCsv();
        httpStop();
    }
    void handleFillUpsCsv(){
        sendHttpHeader(CONTENT_CSV);
        server.sendContent(F("\"time\";\"consumed s\";\"consumed kg\"\r\n"));
        Database::fillUpsCsv();
        httpStop();
    }
    void handleLogCsv(){
        sendHttpHeader(CONTENT_CSV);
        server.sendContent(F("\"time\";\"level\";\"text\"\r\n"));
        eventLog::logCsv();
        httpStop();
    }
    void handleClearLog() {
            server.send(200,"text/html",F("Cleared"));
            eventLog::clearLog();
    }
    void handleCleardb() {
            server.send(200,"text/html",F("Cleared"));
            Database::clearDb();
    }
     void handleGetNtp() {
            //server.send(200,"text/html",F("NTP called"));
            time_t time=timesync::TimeManager::getNtpTime();
            server.send(200,"text/html",timesync::TimeManager::hrfTime(&time));
            if (time) {
                timesync::TimeManager::setTime(time);

            }

    }
    void handleOther() {
        if (!handleByExt()) redirectHome();
    }
    void sendContent(String &buffer) {
        server.sendContent(buffer);
    }
}
