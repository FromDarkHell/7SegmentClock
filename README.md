## 7SegmentClock

A simple IoT-connected clock with two TM1637 LED displays and [IotWebConf](https://github.com/prampec/IotWebConf). The clock syncs time via NTP, and optionally fetches the current temperature from [Open-Meteo](https://open-meteo.com/)

### Features
- NTP-based clock
- Dual TM1637 displays
    * Time (HH:MM, in 12-hour format)
    * Temperature in fahrenheit (updates every hour)
* Web configuration via [IotWebConf](https://github.com/prampec/IotWebConf)
* Simple idle-animations while initializing

### Hardware
- ESP8266 (tested on a NodeMCU 1.0)

### Software
- [IotWebConf](https://github.com/prampec/IotWebConf)
- [TM1637TinyDisplay](https://github.com/jasonacox/TM1637TinyDisplay)
- [ArduinoJSON](https://arduinojson.org/)
- [NTPClient](https://github.com/arduino-libraries/NTPClient)

### Installation
1. Clone the repo.
2. Open in Arduino IDE or PlatformIO.
3. Install dependencies listed above.
4. Flash to your ESP8266 board.
5. On first boot, connect to the AP exposed by the device to configure WiFi and location.

