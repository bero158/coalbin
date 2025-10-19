#pragma once
#include "settings.h"
#include <ESP8266WebServer.h>


namespace webserver {
 //   const String www_username = emptyString;
 //   const String www_password = emptyString;
    void setup();
  //  void displayBasicData();
    void update();
    void sendContent(String &buffer);
  //  extern ESP8266WebServer server;
}