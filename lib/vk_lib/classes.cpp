#include "classes.h"
#include "config.h"
#include "html_const.h"
#include "display.h"
#include "radio.h"

extern WorkSPIFFS myFS;
extern Display display;
extern Radio radio;
extern WorkSPIFFS::ConfigData config;

// ============================================================
//  РЕАЛИЗАЦИЯ ConfigData
// ============================================================

WorkSPIFFS::ConfigData::ConfigData()
    : currentStation(DEFAULT_STATION),
      volume(DEFAULT_VOLUME),
      stations(nullptr),
      stationCount(0) {
    for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
        ssids[i] = "";
        passwords[i] = "";
    }
    loadDefaultStations();
}

WorkSPIFFS::ConfigData::~ConfigData() {
    if (stations != nullptr) {
        delete[] stations;
        stations = nullptr;
        stationCount = 0;
    }
}

void WorkSPIFFS::ConfigData::loadDefaultStations() {
    if (stations != nullptr) {
        delete[] stations;
        stations = nullptr;
        stationCount = 0;
    }

    stationCount = min((int)DEFAULT_STATIONS_COUNT, MAX_STATIONS);
    stations = new StationEntry[stationCount];

    for (int i = 0; i < stationCount; i++) {
        stations[i].name = STATION_LIST[i].name;
        stations[i].url  = STATION_LIST[i].url;
    }
}

String WorkSPIFFS::ConfigData::getCurrentStationName() const {
    if (stations != nullptr && currentStation >= 0 && currentStation < stationCount) {
        return stations[currentStation].name;
    }
    return "No station";
}

String WorkSPIFFS::ConfigData::getCurrentStationURL() const {
    if (stations != nullptr && currentStation >= 0 && currentStation < stationCount) {
        return stations[currentStation].url;
    }
    return "";
}

// ============================================================
//  РЕАЛИЗАЦИЯ WorkSPIFFS
// ============================================================

WorkSPIFFS::WorkSPIFFS() : _mounted(false) {}

WorkSPIFFS::~WorkSPIFFS() {
    if (_mounted) {
        LittleFS.end();
    }
}

bool WorkSPIFFS::begin() {
    _mounted = LittleFS.begin(true);
    if (!_mounted) return false;

    #if defined(DELETE_CURRENT_CONFIG) && (DELETE_CURRENT_CONFIG == 1)
    resetConfig();
    #endif

    if (!LittleFS.exists(_configFile)) {
        File f = LittleFS.open(_configFile, "w");
        if (f) f.close();
    }
    return true;
}

void WorkSPIFFS::setDefaults(ConfigData& data) {
    for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
        data.ssids[i] = "";
        data.passwords[i] = "";
    }
    data.currentStation = DEFAULT_STATION;
    data.volume = DEFAULT_VOLUME;

    if (data.stations == nullptr) {
        data.loadDefaultStations();
    }
}

bool WorkSPIFFS::resetConfig() {
    if (!_mounted) return false;
    if (LittleFS.exists(_configFile)) {
        return LittleFS.remove(_configFile);
    }
    return true;
}

bool WorkSPIFFS::loadConfig(ConfigData& data) {
    if (!_mounted) {
        setDefaults(data);
        return false;
    }

    setDefaults(data);

    File file = LittleFS.open(_configFile, "r");
    if (!file) return false;

    int fileStationCount = -1;
    while (file.available()) {
        String line = file.readStringUntil('\n');
        line.trim();
        if (line.startsWith("stationCount=")) {
            fileStationCount = line.substring(line.indexOf('=') + 1).toInt();
            break;
        }
    }
    file.seek(0);

    if (fileStationCount > 0 && fileStationCount <= MAX_STATIONS) {
        if (data.stations != nullptr) delete[] data.stations;
        data.stations = new StationEntry[fileStationCount];
        data.stationCount = fileStationCount;
        for (int i = 0; i < data.stationCount; i++) {
            if (i < (int)DEFAULT_STATIONS_COUNT) {
                data.stations[i].name = STATION_LIST[i].name;
                data.stations[i].url  = STATION_LIST[i].url;
            }
        }
    }

    while (file.available()) {
        String line = file.readStringUntil('\n');
        line.trim();
        if (line.length() == 0 || line.startsWith("#")) continue;

        int eqPos = line.indexOf('=');
        if (eqPos < 0) continue;

        String key = line.substring(0, eqPos);
        String value = line.substring(eqPos + 1);

        if (key == "ssid") {
            if (data.ssids[0].isEmpty()) data.ssids[0] = value;
        } else if (key == "password") {
            if (data.passwords[0].isEmpty()) data.passwords[0] = value;
        } else if (key.startsWith("ssid")) {
            int idx = key.substring(4).toInt();
            if (idx >= 0 && idx < WIFI_NETWORKS_COUNT) data.ssids[idx] = value;
        } else if (key.startsWith("pass")) {
            int idx = key.substring(4).toInt();
            if (idx >= 0 && idx < WIFI_NETWORKS_COUNT) data.passwords[idx] = value;
        } else if (key == "volume") {
            data.volume = constrain(value.toInt(), 0, 9);
        } else if (key == "currentStation") {
            data.currentStation = value.toInt();
        } else if (key.startsWith("station[")) {
            int startIdx = key.indexOf('[') + 1;
            int endIdx = key.indexOf(']');
            int idx = key.substring(startIdx, endIdx).toInt();
            String field = key.substring(key.indexOf('.') + 1);

            if (data.stations != nullptr && idx >= 0 && idx < data.stationCount) {
                if (field == "name") data.stations[idx].name = value;
                else if (field == "url") data.stations[idx].url = value;
            }
        }
    }
    file.close();

    if (data.currentStation >= data.stationCount || data.currentStation < 0) {
        data.currentStation = 0;
    }

    #if DEBUG_MODE
    Serial.printf("[WorkSPIFFS] Конфиг прочитан: станций=%d, громкость=%d/9\n",
                  data.stationCount, data.volume);
    #endif
    return true;
}

bool WorkSPIFFS::saveConfig(const ConfigData& data) {
    if (!_mounted) return false;

    File file = LittleFS.open(_configFile, "w");
    if (!file) return false;

    for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
        file.println("ssid" + String(i) + "=" + data.ssids[i]);
        file.println("pass" + String(i) + "=" + data.passwords[i]);
    }
    file.println("volume=" + String(data.volume));
    file.println("currentStation=" + String(data.currentStation));
    file.println("stationCount=" + String(data.stationCount));

    if (data.stations != nullptr) {
        for (int i = 0; i < data.stationCount; i++) {
            file.println("station[" + String(i) + "].name=" + data.stations[i].name);
            file.println("station[" + String(i) + "].url=" + data.stations[i].url);
        }
    }
    file.close();

    #if DEBUG_MODE
    Serial.printf("[WorkSPIFFS] Конфиг сохранен (%d станций, %d сетей Wi-Fi)\n",
                  data.stationCount, WIFI_NETWORKS_COUNT);
    #endif
    return true;
}

// ============================================================
//  РЕАЛИЗАЦИЯ WiFiConnect (ПОДКЛЮЧЕНИЕ К 3 СЕТЯМ ПО ОЧЕРЕДИ)
// ============================================================

WiFiConnect::WiFiConnect()
    : _mode(Mode::DISCONNECTED),
      targetSSID(""),
      targetPassword(""),
      apSSID(DEFAULT_SSID),
      apPassword(DEFAULT_PASSWORD) {}

void WiFiConnect::setAPCredentials(const String& ssid, const String& password) {
    apSSID = ssid;
    apPassword = password;
}

bool WiFiConnect::setupWiFi(WorkSPIFFS::ConfigData& config, unsigned long timeoutMs) {
    // 1. Проверяем, задана ли хотя бы одна сеть
    bool anyConfigured = false;
    for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
        config.ssids[i].trim();
        if (!config.ssids[i].isEmpty()) {
            anyConfigured = true;
        }
    }

    if (!anyConfigured) {
        #if DEBUG_MODE
        Serial.println("[WiFi] Сети не заданы в памяти, запуск AP...");
        #endif
        startAPMode();
        return false;
    }

    // 2. Предварительное сканирование эфира
    WiFi.mode(WIFI_STA);
    vTaskDelay(100 / portTICK_PERIOD_MS);

    #if DEBUG_MODE
    Serial.println("[WiFi] Сканирование доступных сетей...");
    #endif

    int foundCount = WiFi.scanNetworks(false, false);

    // Определяем наилучший уровень сигнала (RSSI) для каждой из 3 сохранённых сетей
    int bestRssi[WIFI_NETWORKS_COUNT];
    bool isVisible[WIFI_NETWORKS_COUNT];
    for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
        bestRssi[i] = -1000;
        isVisible[i] = false;
    }

    if (foundCount > 0) {
        for (int n = 0; n < foundCount; n++) {
            String scannedSsid = WiFi.SSID(n);
            int rssi = WiFi.RSSI(n);
            for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
                if (!config.ssids[i].isEmpty() && scannedSsid == config.ssids[i]) {
                    isVisible[i] = true;
                    if (rssi > bestRssi[i]) {
                        bestRssi[i] = rssi;
                    }
                }
            }
        }
    }
    WiFi.scanDelete(); // Освобождаем память от результатов сканирования

    // 3. Сортируем видимые сохранённые сети по убыванию уровня сигнала (сначала самый сильный)
    int order[WIFI_NETWORKS_COUNT];
    int visibleCount = 0;
    for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
        if (isVisible[i]) {
            order[visibleCount++] = i;
        }
    }

    for (int a = 0; a < visibleCount - 1; a++) {
        for (int b = a + 1; b < visibleCount; b++) {
            if (bestRssi[order[b]] > bestRssi[order[a]]) {
                int tmp = order[a];
                order[a] = order[b];
                order[b] = tmp;
            }
        }
    }

    // 4. Подключаемся только к найденным в эфире сетям (начиная с самого сильного сигнала)
    if (visibleCount > 0) {
        for (int k = 0; k < visibleCount; k++) {
            int idx = order[k];
            #if DEBUG_MODE
            Serial.printf("[WiFi] Найдена сеть [%d/3]: %s (RSSI: %d dBm). Подключение...\n",
                          idx + 1, config.ssids[idx].c_str(), bestRssi[idx]);
            #endif

            if (connectToWiFi(config.ssids[idx], config.passwords[idx], timeoutMs)) {
                targetSSID = config.ssids[idx];
                targetPassword = config.passwords[idx];
                _mode = Mode::STA;
                WiFi.setSleep(false);

                #if DEBUG_MODE
                Serial.printf("[WiFi] Подключено к %s! IP: %s\n",
                              targetSSID.c_str(), WiFi.localIP().toString().c_str());
                #endif
                setupWebServer();
                return true;
            }
        }
    } else {
        // Резервный проход на случай, если нужный роутер работает со скрытым SSID
        #if DEBUG_MODE
        Serial.println("[WiFi] Известные сети в эфире не видны, пробуем скрытые SSID...");
        #endif
        for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
            if (config.ssids[i].isEmpty()) continue;
            if (connectToWiFi(config.ssids[i], config.passwords[i], timeoutMs)) {
                targetSSID = config.ssids[i];
                targetPassword = config.passwords[i];
                _mode = Mode::STA;
                WiFi.setSleep(false);
                setupWebServer();
                return true;
            }
        }
    }

    // 5. Если ни одна сеть не ответила — запускаем точку доступа AP
    #if DEBUG_MODE
    Serial.println("[WiFi] Не удалось подключиться ни к одной из 3 сетей, переход в режим AP...");
    #endif
    startAPMode();
    return false;
}

bool WiFiConnect::connectToWiFi(const String& ssid, const String& password, unsigned long timeoutMs) {
    if (WiFi.status() == WL_CONNECTED) WiFi.disconnect(true);
    vTaskDelay(100 / portTICK_PERIOD_MS);
    WiFi.mode(WIFI_STA);
    vTaskDelay(100 / portTICK_PERIOD_MS);

    WiFi.begin(ssid.c_str(), password.c_str());

    unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < timeoutMs) {
        vTaskDelay(500 / portTICK_PERIOD_MS);
        #if DEBUG_MODE
        Serial.print(".");
        #endif
    }
    #if DEBUG_MODE
    Serial.println();
    #endif

    return WiFi.status() == WL_CONNECTED;
}

void WiFiConnect::startAPMode() {
    WiFi.disconnect(true);
    vTaskDelay(100 / portTICK_PERIOD_MS);
    WiFi.mode(WIFI_AP);
    vTaskDelay(100 / portTICK_PERIOD_MS);

    WiFi.softAP(apSSID.c_str(), apPassword.c_str());
    _mode = Mode::AP;

    display.showAPInfo(WiFi.softAPIP().toString(), apSSID, apPassword);
    setupWebServer();
}

bool WiFiConnect::isConnected() const {
    return (WiFi.status() == WL_CONNECTED);
}

String WiFiConnect::getIPAddress() {
    return isConnected() ? WiFi.localIP().toString() : "0.0.0.0";
}

String WiFiConnect::getAPIPAddress() {
    if (WiFi.getMode() == WIFI_AP || WiFi.getMode() == WIFI_AP_STA) {
        return WiFi.softAPIP().toString();
    }
    return "0.0.0.0";
}

String WiFiConnect::getCurrentSSID() {
    return targetSSID;
}

void WiFiConnect::disconnect() {
    WiFi.disconnect(true);
    _mode = Mode::DISCONNECTED;
}

void WiFiConnect::setupWebServer() {
    _server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
        extern String htmlWeb;
        AsyncWebServerResponse *response = request->beginResponse(
            200, "text/html", (const uint8_t*)htmlWeb.c_str(), htmlWeb.length()
        );
        response->addHeader("Cache-Control", "no-cache, no-store, must-revalidate");
        request->send(response);
    });

    _server.on("/config", HTTP_GET, [&config](AsyncWebServerRequest *request) {
        String json = "{";
        for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
            json += "\"ssid" + String(i) + "\":\"" + config.ssids[i] + "\",";
            json += "\"pass" + String(i) + "\":\"" + config.passwords[i] + "\",";
        }
        json += "\"volume\":" + String(config.volume) + ",";
        json += "\"currentStation\":" + String(config.currentStation) + ",";
        json += "\"stations\":[";
        for (int i = 0; i < config.stationCount; i++) {
            if (i > 0) json += ",";
            json += "{\"name\":\"" + config.stations[i].name + "\",";
            json += "\"url\":\"" + config.stations[i].url + "\"}";
        }
        json += "]}";
        request->send(200, "application/json", json);
    });

    _server.on("/save_config", HTTP_POST, [this](AsyncWebServerRequest *request) {
        for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
            String sParam = "ssid" + String(i);
            String pParam = "pass" + String(i);
            if (request->hasParam(sParam, true)) {
                config.ssids[i] = request->getParam(sParam, true)->value();
                config.ssids[i].trim();
            }
            if (request->hasParam(pParam, true)) {
                config.passwords[i] = request->getParam(pParam, true)->value();
            }
        }

        if (isSTA()) {
            for (int i = 0; i < config.stationCount; i++) {
                String nameParam = "stationName[" + String(i) + "]";
                String urlParam = "stationURL[" + String(i) + "]";
                if (request->hasParam(nameParam, true)) {
                    config.stations[i].name = request->getParam(nameParam, true)->value();
                }
                if (request->hasParam(urlParam, true)) {
                    config.stations[i].url = request->getParam(urlParam, true)->value();
                }
            }
            if (request->hasParam("volume", true)) {
                config.volume = constrain(request->getParam("volume", true)->value().toInt(), 0, 9);
            }
            if (request->hasParam("currentStation", true)) {
                config.currentStation = request->getParam("currentStation", true)->value().toInt();
            }

            extern QueueHandle_t globalRadioQueue;
            if (globalRadioQueue != nullptr) {
                AudioMessage msg = {CMD_SAVE, 0};
                xQueueSend(globalRadioQueue, &msg, 0);
                request->send(200, "application/json", "{\"status\":\"ok\"}");
            } else {
                request->send(500, "application/json", "{\"status\":\"error\"}");
            }
        } else {
            myFS.saveConfig(config);
            request->send(200, "application/json", "{\"status\":\"ok\"}");
            vTaskDelay(500 / portTICK_PERIOD_MS);
            ESP.restart();
        }
    });

    _server.on("/cmd", HTTP_GET, [this](AsyncWebServerRequest *request) {
        if (!isSTA()) {
            request->send(403, "application/json", "{\"status\":\"error\"}");
            return;
        }
        if (request->hasParam("action")) {
            String action = request->getParam("action")->value();
            if (action == "toggle") radio.togglePlay();
            else if (action == "next") radio.nextStation();
            else if (action == "prev") radio.previousStation();
            request->send(200, "application/json", "{\"status\":\"ok\"}");
        } else {
            request->send(400, "application/json", "{\"status\":\"error\"}");
        }
    });

    _server.on("/volume", HTTP_POST, [this](AsyncWebServerRequest *request) {
        if (!isSTA()) {
            request->send(403, "application/json", "{\"status\":\"error\"}");
            return;
        }
        if (request->hasParam("volume", true)) {
            int vol = constrain(request->getParam("volume", true)->value().toInt(), 0, 9);
            config.volume = vol;
            radio.setVolume(vol);
            request->send(200, "application/json", "{\"status\":\"ok\"}");
        } else {
            request->send(400, "application/json", "{\"status\":\"error\"}");
        }
    });

    _server.on("/state", HTTP_GET, [this](AsyncWebServerRequest *request) {
        if (!isSTA()) {
            request->send(403, "application/json", "{\"status\":\"error\"}");
            return;
        }
        String json = "{";
        json += "\"stationName\":\"" + radio.getCurrentStationName() + "\",";
        json += "\"currentStation\":" + String(radio.getCurrentStationIndex()) + ",";
        json += "\"volume\":" + String(radio.getVolume()) + ",";
        json += "\"isPlaying\":" + String(radio.isPlaying() ? "true" : "false");
        json += "}";
        request->send(200, "application/json", json);
    });

    _server.begin();
}
