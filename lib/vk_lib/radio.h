#ifndef RADIO_H
#define RADIO_H

#include <Arduino.h>
#include <M5Unified.h>
#include <time.h>
#include "Audio.h"

#include "config.h"
#include "classes.h"
#include "display.h"
#include "GyroJoystick.h"

enum RadioCommandType {
    CMD_PLAY_STATION,
    CMD_NEXT_STATION,
    CMD_PREV_STATION,
    CMD_STOP,
    CMD_VOLUME,
    CMD_SAVE
};

struct AudioMessage {
    RadioCommandType type;
    int value;
};

extern QueueHandle_t globalRadioQueue;

class Radio {
public:
    Radio();
    void begin(WorkSPIFFS::ConfigData& cfg);

    void playStation(int index);
    void nextStation();
    void previousStation();
    void togglePlay();
    void setVolume(uint8_t vol);
    void toggleGesture();
    void setScrollText(const String& text);

    int getCurrentStationIndex() const { return _currentStation; }
    String getCurrentStationName() const;
    uint8_t getVolume() const { return _volume; }
    bool isPlaying() const { return _isPlaying; }
    bool isGestureEnabled() const { return _gestureEnabled; }

    void onAudioInfo(Audio::msg_t m);

private:
    WorkSPIFFS::ConfigData* _cfg;
    GyroJoystick _gyro;
    Audio _audio;

    int _currentStation;
    uint8_t _volume;
    bool _isPlaying;
    bool _gestureEnabled;
    String _scrollText;
    int _scrollPos;

    unsigned long _lastTimeUpdate;
    unsigned long _lastScrollUpdate;

    void startStream(int index);
    void stopStream();
    String getFormattedTime();
    void handleInputs();
    void applyVolume(uint8_t vol);

    static void uiTaskWrapper(void* param);
    void uiTaskLoop();
};

extern Radio radio;
extern Display display;
extern WorkSPIFFS myFS;
extern WiFiConnect wifi;

#endif // RADIO_H
