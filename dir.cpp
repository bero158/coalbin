#include "settings.h"
#include <SPI.h>
#include <FS.h>
namespace dir { 
void listDir(String dirpath){
Dir dir = SPIFFS.openDir(dirpath);
String levelStr;
   while (dir.next()) {
       size_t fileSize = dir.fileSize();
       Serial.printf("%s, size: %ld\n", (levelStr+dir.fileName()).c_str(), (long) fileSize);
    } 
}

void rmDir(String dirpath){
Dir dir = SPIFFS.openDir(dirpath);
   while (dir.next()) {
       if (dir.fileName().substring(0,dirpath.length())==dirpath) SPIFFS.remove(dir.fileName());
    } 
}


void setup() {
    #ifdef _DEBUG
        Serial.println("listdir setup - start");
    #endif
    Serial.println("\n----DIR: /");
    listDir("/");
    #ifdef _DEBUG
        Serial.println("listdir setup - end");
    #endif
}
}