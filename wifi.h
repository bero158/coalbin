#pragma once
namespace WifiHelper {
    bool setup();
    int getWifiQuality();
    void forgetWiFi();
    void update();
    String getHostName();
};