namespace binled {
    enum ledMode {
        off,
        on,
        wifiInConfigMode,
        emptyBin,
        forgetWiFi,
        live
    };
    void setup();
    void mode(ledMode reqMode);
    void update();
}