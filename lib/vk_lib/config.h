// ============================================================
//  config.h - Конфигурация системы и аппаратных пинов M5StickS3
// ============================================================

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ============================================================
//  РЕЖИМ ОТЛАДКИ (Serial Monitor)
// ============================================================
#define DEBUG_MODE          0       // 1 - вывод логов в Serial, 0 - отключен

// ============================================================
//  ПАРАМЕТРЫ СЕТИ И СИСТЕМЫ ПО УМОЛЧАНИЮ
// ============================================================
#define DEFAULT_SSID     "VK_Radio"
#define DEFAULT_PASSWORD "12345678"
#define WIFI_NETWORKS_COUNT 3

#define CONFIG_FILE             "/config.json"    // Файл в LittleFS
#define DELETE_CURRENT_CONFIG   0                 // 0 - обычный запуск, 1 - удалить текущий конфиг при старте
#define MAX_STATIONS        50                // Максимум радиостанций
#define WIFI_TIMEOUT_MS     5000              // Таймаут подключения (10 сек)
#define WATCHDOG_TIMEOUT_S  30                // Сторожевой таймер (30 сек)

// ============================================================
//  АУДИО И ИНТЕРФЕЙС ПО УМОЛЧАНИЮ
// ============================================================
#define DEFAULT_VOLUME      5                 // Громкость от 0 до 9
#define DEFAULT_STATION     0                 // Индекс текущей станции
#define DEFAULT_BRIGHTNESS  80                // Яркость экрана (0-255)
#define DEFAULT_GESTURE     0                 // Жесты (0 - выкл, 1 - вкл)

// ============================================================
//  НАСТРОЙКИ ВРЕМЕНИ (NTP - основной и два страховочных)
// ============================================================
#define NTP_SERVER_1        "pool.ntp.org"
#define NTP_SERVER_2        "ru.pool.ntp.org"
#define NTP_SERVER_3        "time.google.com"
#define GMT_OFFSET_SEC      10800             // +3 часа (Москва)
#define DAYLIGHT_OFFSET_SEC 0

// ============================================================
//  ПИНЫ M5STICK-S3 (PM1 I2C и I2S кодек ES8311)
// ============================================================
#define PM1_SDA_PIN         47
#define PM1_SCL_PIN         48

// I2S Аудио Встроенного кодека ES8311 на M5StickS3
#define I2S_BCLK_PIN        17      // Bit Clock (SCLK)
#define I2S_LRC_PIN         15      // Left/Right Clock (WS)
#define I2S_DIN_PIN         14      // Data Out (DOUT)
#define I2S_MCLK_PIN        18      // Master Clock (MCLK)

// ============================================================
//  ЗАВОДСКОЙ СПИСОК ИЗ 10 СТАНЦИЙ (Retro FM переведён на AAC)
// ============================================================
struct DefaultStation {
    const char* name;
    const char* url;
};

static const DefaultStation STATION_LIST[] = {
    {"Dorozhnoe Radio", "http://emgregion.hostingradio.ru:8064/moscow.dorognoe.mp3"},
    {"Monte Carlo",     "http://montecarlo.hostingradio.ru/montecarlo96.aacp"},
    {"Boot Liquor",     "http://ice5.somafm.com/bootliquor-128-aac"},
    {"Folk Forward",    "http://ice5.somafm.com/folkfwd-128-aac"},
    {"Classic Country", "http://strm112.1.fm/ccountry_mobile_mp3"},
    {"Real Country",    "http://listen.181fm.com/181-realcountry_128k.mp3"},
    {"Country Hits",    "http://strm112.1.fm/acountry_mobile_mp3"},
    {"60s-70s Hits",    "http://strm112.1.fm/60s_70s_mobile_mp3"},
    {"Magic 80s",       "http://strm112.1.fm/magic80_mobile_mp3"},
    {"Love Classics",   "http://strm112.1.fm/loveclassics_mobile_mp3"}
};

#define DEFAULT_STATIONS_COUNT 10

// ============================================================
//  НАСТРОЙКИ ГИРОСКОПА И ЖЕСТОВ (ДЛЯ GyroJoystick)
// ============================================================
#define GYRO_MEDIAN_WINDOW      5       // Размер окна медианного фильтра
#define GYRO_ALPHA              0.35f   // Коэффициент сглаживания Low-Pass
#define GYRO_SHAKE_THRESHOLD    0.85f   // Порог встряхивания по оси Z (g)
#define GYRO_PITCH_THRESHOLD    140.0f  // Порог тангажа (град/сек)
#define GYRO_ROLL_THRESHOLD     140.0f  // Порог крена (град/сек)
#define GYRO_DEBOUNCE_MS        600     // Защита от дребезга (мс)
#define TIME_GYROSCOPE_BOUNCE   200     // Окно накопления жеста (мс)

// Коды команд гироскопа
#define GYRO_CMD_NONE           0
#define GYRO_CMD_SHAKE          1
#define GYRO_CMD_ROLL_DOWN      2
#define GYRO_CMD_ROLL_UP        3
#define GYRO_CMD_PITCH_FWD      4
#define GYRO_CMD_PITCH_BWD      5

#endif // CONFIG_H
