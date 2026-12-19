#pragma once

#include <Arduino.h>
#include <LittleFS.h>
#include <Network.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include "config.h"

struct StationEntry {
    String name;
    String url;
};

class WorkSPIFFS {
public:
    struct ConfigData {
        String ssids[WIFI_NETWORKS_COUNT];
        String passwords[WIFI_NETWORKS_COUNT];
        int currentStation;
        int volume;

        StationEntry* stations;
        int stationCount;

        ConfigData();
        ~ConfigData();

        ConfigData(const ConfigData&) = delete;
        ConfigData& operator=(const ConfigData&) = delete;

        void loadDefaultStations();
        String getCurrentStationName() const;
        String getCurrentStationURL() const;
    };

    WorkSPIFFS();
    ~WorkSPIFFS();

    bool begin();
    bool resetConfig();
    bool loadConfig(ConfigData& data);
    bool saveConfig(const ConfigData& data);
    void setDefaults(ConfigData& data);

private:
    String _configFile = CONFIG_FILE;
    bool _mounted;
};

class WiFiConnect {
public:
    enum class Mode { STA, AP, DISCONNECTED, ERROR };

    WiFiConnect();

    void setAPCredentials(const String& ssid, const String& password);
    bool setupWiFi(WorkSPIFFS::ConfigData& config, unsigned long timeoutMs = WIFI_TIMEOUT_MS);

    Mode getMode() const { return _mode; }
    bool isSTA() const { return _mode == Mode::STA; }
    bool isAP() const { return _mode == Mode::AP; }
    bool isConnected() const;

    String getIPAddress();
    String getAPIPAddress();
    String getCurrentSSID();
    void disconnect();

private:
    Mode _mode;
    String targetSSID;
    String targetPassword;
    String apSSID;
    String apPassword;
    AsyncWebServer _server{80};

    bool connectToWiFi(const String& ssid, const String& password, unsigned long timeoutMs);
    void startAPMode();
    void setupWebServer();
};
