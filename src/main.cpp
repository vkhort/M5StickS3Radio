#include <Arduino.h>
#include <Network.h>
#include <WiFi.h>
#include <Wire.h>
#include <M5Unified.h>
#include <M5PM1.h>

#include "config.h"
#include "classes.h"
#include "radio.h"
#include "display.h"
#include "html_const.h"

Display display;
WorkSPIFFS myFS;
WorkSPIFFS::ConfigData config;
WiFiConnect wifi;
Radio radio;
M5PM1 pm1;
String htmlWeb = "";

void initStickS3AudioHardware() {
    M5.Speaker.begin();
    M5.Speaker.setVolume(180);
    M5.Speaker.tone(1000, 100);
    delay(150);
    M5.Speaker.end();

    auto sda = M5.getPin(m5::pin_name_t::in_i2c_sda);
    auto scl = M5.getPin(m5::pin_name_t::in_i2c_scl);
    M5.In_I2C.release();
    Wire.begin(sda, scl, 100000U);

    if (pm1.begin(&Wire, M5PM1_DEFAULT_ADDR, sda, scl, M5PM1_I2C_FREQ_100K) == M5PM1_OK) {
        pm1.gpioSetFunc(M5PM1_GPIO_NUM_3, M5PM1_GPIO_FUNC_GPIO);
        pm1.pinMode(M5PM1_GPIO_NUM_3, OUTPUT);
        pm1.digitalWrite(M5PM1_GPIO_NUM_3, HIGH);
        #if DEBUG_MODE
        Serial.println("[PM1] Speaker amplifier (PYG3) enabled!");
        #endif
    }

    Wire.end();
    M5.In_I2C.begin(I2C_NUM_1, sda, scl);
}

void setup() {
    auto cfg = M5.config();
    cfg.internal_spk = true;
    cfg.external_spk = false;
    cfg.internal_mic = false;
    M5.begin(cfg);

    Serial.begin(115200);
    #if DEBUG_MODE
    delay(1000);
    Serial.setTxTimeoutMs(0);
    Serial.println("\n======================================================");
    Serial.println("===         M5StickS3 Radio v2.1 (AudioI2S)        ===");
    Serial.println("======================================================");
    #endif

    initStickS3AudioHardware();

    display.begin();
    display.showStartup("", 0);

    if (myFS.begin()) {
        myFS.loadConfig(config);
        display.showStartup("", config.stationCount);
    } else {
        display.showError("LittleFS failed");
        while (true) { delay(100); }
    }

    wifi.setupWiFi(config);

    htmlWeb.reserve(25000);
    htmlWeb = String(HTML_HEADER);
    if (wifi.isSTA()) {
        htmlWeb += String(HTML_STA_BODY);
    }
    htmlWeb += String(HTML_AP_BODY);
    htmlWeb += String(HTML_SCRIPT);

    for (int i = 0; i < WIFI_NETWORKS_COUNT; i++) {
        htmlWeb.replace("{SSID" + String(i) + "}", config.ssids[i]);
        htmlWeb.replace("{PASS" + String(i) + "}", config.passwords[i]);
    }

    if (wifi.isSTA()) {
        radio.begin(config);
    }

    #if DEBUG_MODE
    Serial.println("[SYSTEM] Настройка setup() успешно завершена.");
    #endif
}

void loop() {
    delay(10);
}
