# M5StickS3 Radio v2.1 📻

[🇷🇺 Russian version (README_RU.md)](README_RU.md)

An internet radio receiver based on the **M5StickS3** (ESP32-S3) supporting **MP3 and AAC/AACP streams**, gyroscope gesture control, and a built-in asynchronous web interface.

> **Project Continuity:** This project is an evolution of **M5StickRadio** [https://github.com] (originally developed for the **M5StickC Plus**). Migrating to the ESP32-S3 with PSRAM enabled full decoding of modern AAC/AAC+ streams, integration with the ES8311 audio codec and M5PM1 power controller, and intelligent multi-network Wi-Fi roaming.
<img width="480" height="270" alt="m5stickS3_radio" src="https://github.com/user-attachments/assets/13fdd203-cc81-4fb6-bece-2a8505892bc3" />

## ✨ Key Features

* **MP3 & AAC / AAC+ Support**: Powered by the **ESP32-audioI2S** engine with a 655 KB PSRAM buffer for stable playback of streams of any bitrate and format, automatically parsing live track titles (ICY metadata).
* **Multi-Threaded Architecture (FreeRTOS)**: Network audio decoding and UI tasks are separated across ESP32-S3 cores — audio never stutters during web requests, screen updates, or sensor polling.
* **Smart Wi-Fi (Up to 3 Networks)**: On startup, the device scans the air, matches available networks against 3 saved credentials, sorts them by signal strength (RSSI), and connects to the strongest one. Falls back to the `VK_Radio` Access Point (`192.168.4.1`) if none are available.
* **Asynchronous Web Interface**: Convenient remote control in any smartphone or PC browser — switch stations, adjust volume, edit the 10-station preset list, and configure up to 3 Wi-Fi networks with LittleFS persistence.
* **Informative Display**: NTP time synchronization, volume indicator (0–9), gyroscope status icon, and smooth marquee scrolling for station names and live track titles.

| AP Configuration Mode | 3 Wi-Fi Networks Setup | Web Remote Control |

<img width="473" height="726" alt="web_control" src="https://github.com/user-attachments/assets/27954112-ba61-40c8-82a0-c5ae5a256ce8" />
<img width="4000" height="3000" alt="m5sticks3_radio" src="https://github.com/user-attachments/assets/9a20809d-a648-4545-974e-108906d43d06" />
<img width="613" height="340" alt="ap_mode" src="https://github.com/user-attachments/assets/ec6d6654-e818-45a8-9422-664d6cb063b0" />

| :---: | :---: | :---: |
| ![AP Mode](docs/ap_mode.jpg) | ![Wi-Fi Setup](docs/wifi_setup.png) | ![Web Control](docs/web_control.png) |

## 🎛 Hardware Controls (Buttons)

* **Power Button (Left)**:
  * *Single press*: Power ON.
  * *Double press*: Power OFF.
* **Center Blue Button (BtnA)**:
  * *Short press*: **Play / Stop** audio playback.
  * *Long press (1 sec)*: Toggle gyroscope gesture control ON / OFF.
* **Right Side Button (BtnB)**:
  * *Short press*: Step volume `+1` (`0–9` scale, resets to `0` after maximum).
  * *Long press (1 sec)*: Switch to the next radio station in a loop.

## 🕹 Gesture Control (Gyro-Joystick)

> **Important before enabling:** Hold the **M5StickS3 horizontally with the screen facing up** before activating gesture mode (by long-pressing the blue button) — this position is calibrated as the zero reference point.

* **Tilt Left / Right**: Decrease / Increase volume.
* **Tilt Forward / Backward**: Switch to the next / previous radio station.
* **Shake**: **Play / Stop** (pause or resume stream).

## 🛠 Tech Stack & Build

* **Platform**: VS Code + PlatformIO (`pioarduino` / Arduino Core 3 for ESP32-S3)
* **Libraries**: `M5Unified`, `M5PM1`, `ESP32-audioI2S`, `ESPAsyncWebServer`, `AsyncTCP`, `ArduinoJson`
* **Audio Hardware**: Built-in **ES8311** I2S DAC + **AW8737** power amplifier (controlled via the **M5PM1** power chip).

## 🙏 Acknowledgements

Special thanks to **schreibfaul1** for creating and maintaining the **ESP32-audioI2S** audio library, which enables reliable playback of modern MP3 and AAC/AAC+ streams on the ESP32-S3.

## 📄 License

This project is distributed under the **MIT** License.
