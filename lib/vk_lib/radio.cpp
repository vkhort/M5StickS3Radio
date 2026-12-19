#include "radio.h"

QueueHandle_t globalRadioQueue = nullptr;

static void globalAudioInfoCallback(Audio::msg_t m) {
    radio.onAudioInfo(m);
}

Radio::Radio()
    : _cfg(nullptr),
      _currentStation(0),
      _volume(DEFAULT_VOLUME),
      _isPlaying(false),
      _gestureEnabled(DEFAULT_GESTURE == 1),
      _scrollText("Ready"),
      _scrollPos(0),
      _lastTimeUpdate(0),
      _lastScrollUpdate(0) {}

void Radio::begin(WorkSPIFFS::ConfigData& cfg) {
    _cfg = &cfg;
    _currentStation = 0;
    _cfg->currentStation = 0;
    _volume = constrain(_cfg->volume, 0, 9);

    Audio::audio_info_callback = globalAudioInfoCallback;
    _audio.setPinout(I2S_BCLK_PIN, I2S_LRC_PIN, I2S_DIN_PIN, I2S_MCLK_PIN);
    applyVolume(_volume);

    _gyro.begin();
    configTime(GMT_OFFSET_SEC, DAYLIGHT_OFFSET_SEC, NTP_SERVER_1, NTP_SERVER_2, NTP_SERVER_3);

    display.drawStaticInfo(wifi.getIPAddress());
    display.updateGyroStatus(_gestureEnabled);
    display.updateVolume(_volume);
    display.updateStationName(getCurrentStationName());
    display.updatePlayStatus(false);
    setScrollText("STOP - Press Play");

    globalRadioQueue = xQueueCreate(10, sizeof(AudioMessage));
    xTaskCreatePinnedToCore(uiTaskWrapper, "UITask", 8192, this, 2, NULL, 1);

    M5.BtnA.setHoldThresh(1000);
    M5.BtnB.setHoldThresh(1000);
}

String Radio::getCurrentStationName() const {
    if (_cfg && _cfg->stations != nullptr && _currentStation >= 0 && _currentStation < _cfg->stationCount) {
        return _cfg->stations[_currentStation].name;
    }
    return "No Station";
}

void Radio::playStation(int index) {
    if (!globalRadioQueue) return;
    AudioMessage msg = {CMD_PLAY_STATION, index};
    xQueueSend(globalRadioQueue, &msg, 0);
}

void Radio::nextStation() {
    if (!_cfg || _cfg->stationCount == 0) return;
    _currentStation = (_currentStation + 1) % _cfg->stationCount;
    _cfg->currentStation = _currentStation;

    if (_isPlaying) {
        playStation(_currentStation);
    } else {
        setScrollText("STOP - Press Play");
    }
}

void Radio::previousStation() {
    if (!_cfg || _cfg->stationCount == 0) return;
    _currentStation = (_currentStation - 1 + _cfg->stationCount) % _cfg->stationCount;
    _cfg->currentStation = _currentStation;

    if (_isPlaying) {
        playStation(_currentStation);
    } else {
        setScrollText("STOP - Press Play");
    }
}

void Radio::togglePlay() {
    if (!globalRadioQueue) return;
    xQueueReset(globalRadioQueue);
    if (_isPlaying) {
        AudioMessage msg = {CMD_STOP, 0};
        xQueueSend(globalRadioQueue, &msg, 0);
    } else {
        AudioMessage msg = {CMD_PLAY_STATION, _currentStation};
        xQueueSend(globalRadioQueue, &msg, 0);
    }
}

void Radio::setVolume(uint8_t vol) {
    _volume = constrain(vol, 0, 9);
    if (_cfg) _cfg->volume = _volume;
    if (globalRadioQueue) {
        AudioMessage msg = {CMD_VOLUME, _volume};
        xQueueSend(globalRadioQueue, &msg, 0);
    }
}

void Radio::toggleGesture() {
    _gestureEnabled = !_gestureEnabled;
    setScrollText(_gestureEnabled ? "Gyro Gestures: ON" : "Gyro Gestures: OFF");
}

void Radio::setScrollText(const String& text) {
    if (text.length() > 0 && text != _scrollText) {
        _scrollText = text;
        _scrollPos = 0;
    }
}

void Radio::stopStream() {
    _isPlaying = false;
    _audio.stopSong();
}

void Radio::startStream(int index) {
    if (!_cfg || _cfg->stationCount <= 0) return;

    stopStream();

    _currentStation = (index + _cfg->stationCount) % _cfg->stationCount;
    _cfg->currentStation = _currentStation;

    String url = _cfg->stations[_currentStation].url;
    String name = _cfg->stations[_currentStation].name;

    #if DEBUG_MODE
    Serial.printf("[RADIO] Подключение [%d/%d]: %s (%s)\n",
                  _currentStation + 1, _cfg->stationCount, name.c_str(), url.c_str());
    #endif

    setScrollText("Connecting: " + name + "...");
    applyVolume(_volume);

    if (_audio.connecttohost(url.c_str())) {
        _isPlaying = true;
        setScrollText(name);
    } else {
        _isPlaying = false;
        setScrollText("Stream offline: " + name);
    }
}

void Radio::onAudioInfo(Audio::msg_t m) {
    #if DEBUG_MODE
    Serial.printf("[%s] %s\n", m.s, m.msg);
    #endif

    if (m.e == Audio::evt_streamtitle && m.msg && strlen(m.msg) > 0) {
        setScrollText(String(m.msg));
    }
}

void Radio::uiTaskWrapper(void* param) {
    static_cast<Radio*>(param)->uiTaskLoop();
}

void Radio::uiTaskLoop() {
    uint8_t lastVol = 255;
    int lastStation = -1;
    bool lastPlayState = !_isPlaying;
    bool lastGyroState = !_gestureEnabled;
    AudioMessage msg;

    while (true) {
        while (xQueueReceive(globalRadioQueue, &msg, 0) == pdTRUE) {
            switch (msg.type) {
                case CMD_PLAY_STATION:
                    startStream(msg.value);
                    break;
                case CMD_NEXT_STATION:
                    startStream(_currentStation + 1);
                    break;
                case CMD_PREV_STATION:
                    startStream(_currentStation - 1);
                    break;
                case CMD_STOP:
                    stopStream();
                    setScrollText("STOP - Press Play");
                    break;
                case CMD_VOLUME:
                    applyVolume(msg.value);
                    break;
                case CMD_SAVE:
                    myFS.saveConfig(*_cfg);
                    break;
            }
        }

        _audio.loop();
        M5.update();
        handleInputs();

        unsigned long now = millis();

        if (_currentStation != lastStation) {
            lastStation = _currentStation;
            display.updateStationName(getCurrentStationName());
        }
        if (_volume != lastVol) {
            lastVol = _volume;
            display.updateVolume(_volume);
        }
        if (_isPlaying != lastPlayState) {
            lastPlayState = _isPlaying;
            display.updatePlayStatus(_isPlaying);
        }
        if (_gestureEnabled != lastGyroState) {
            lastGyroState = _gestureEnabled;
            display.updateGyroStatus(_gestureEnabled);
        }

        if (now - _lastScrollUpdate >= 250) {
            _lastScrollUpdate = now;
            if (_scrollText.length() > 38) {
                String padded = _scrollText + "   ***   " + _scrollText;
                int start = _scrollPos % (_scrollText.length() + 9);
                display.updateMetadata(padded.substring(start, start + 38));
                _scrollPos++;
            } else {
                display.updateMetadata(_scrollText);
            }
        }

        if (now - _lastTimeUpdate >= 1000) {
            _lastTimeUpdate = now;
            display.drawTime(getFormattedTime());
        }

        vTaskDelay(5 / portTICK_PERIOD_MS);
    }
}

void Radio::handleInputs() {
    static bool btnAActive = false, btnALongDone = false;
    static unsigned long btnAPressStart = 0, btnALastSeen = 0;

    static bool btnBActive = false, btnBLongDone = false;
    static unsigned long btnBPressStart = 0, btnBLastSeen = 0;

    unsigned long now = millis();

    if (M5.BtnA.isPressed()) {
        btnALastSeen = now;
        if (!btnAActive) {
            btnAActive = true;
            btnALongDone = false;
            btnAPressStart = now;
        } else if (!btnALongDone && (now - btnAPressStart >= 1000)) {
            btnALongDone = true;
            toggleGesture();
        }
    } else if (btnAActive && (now - btnALastSeen > 60)) {
        if (!btnALongDone && (now - btnAPressStart >= 30)) {
            togglePlay();
        }
        btnAActive = false;
        btnALongDone = false;
    }

    if (M5.BtnB.isPressed()) {
        btnBLastSeen = now;
        if (!btnBActive) {
            btnBActive = true;
            btnBLongDone = false;
            btnBPressStart = now;
        } else if (!btnBLongDone && (now - btnBPressStart >= 1000)) {
            btnBLongDone = true;
            nextStation();
        }
    } else if (btnBActive && (now - btnBLastSeen > 60)) {
        if (!btnBLongDone && (now - btnBPressStart >= 30)) {
            uint8_t nextVol = (_volume + 1) > 9 ? 0 : (_volume + 1);
            setVolume(nextVol);
        }
        btnBActive = false;
        btnBLongDone = false;
    }

    if (_gestureEnabled) {
        int act = _gyro.update();
        switch (act) {
            case GYRO_CMD_SHAKE:     togglePlay(); break;
            case GYRO_CMD_PITCH_FWD: nextStation(); break;
            case GYRO_CMD_PITCH_BWD: previousStation(); break;
            case GYRO_CMD_ROLL_UP:   setVolume(_volume > 0 ? _volume - 1 : 0); break;
            case GYRO_CMD_ROLL_DOWN: setVolume(_volume + 1); break;
            default: break;
        }
    }
}

String Radio::getFormattedTime() {
    struct tm timeinfo;
    if (!getLocalTime(&timeinfo, 10)) return "--:--:--";
    char buf[16];
    strftime(buf, sizeof(buf), "%H:%M:%S", &timeinfo);
    return String(buf);
}

void Radio::applyVolume(uint8_t vol) {
    uint8_t audioVol = (vol == 0) ? 0 : map(vol, 1, 9, 3, 16);
    _audio.setVolume(audioVol);
}
