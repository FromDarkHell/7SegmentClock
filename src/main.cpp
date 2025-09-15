#include <ArduinoJson.h>
#include <NTPClient.h>
#include "Arduino.h"
#include "display.h"
#include "dst.h"
#include "web.h"

// Weather Definitions

#define LATITUDE 0
#define LONGITUDE 0
#define TIMEZONE "America/Chicago"
#define UNIT "fahrenheit"

// Timezone / Scheduling Definitions
#define GMT_OFFSET -6
#define NTP_SERVER "pool.ntp.org"

bool NTPInitialized = false;
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, NTP_SERVER);

// Wiring / TM1637 Definitions
#define TEMP_CLK D0
#define TEMP_DIO D1

#define TIME_CLK D6
#define TIME_DIO D5

#define BRIGHTNESS 4

TM1637TinyDisplay timeDisplay(TIME_CLK, TIME_DIO);
TM1637TinyDisplay tempDisplay(TEMP_CLK, TEMP_DIO);

int lastHour = 0xFFFFFFFF;
int lastMinute = 0xFFFFFFFF;

void setup() {
    Serial.begin(115200);
    Serial.println();
    Serial.println("Starting up...");

    web_init();

    timeDisplay.begin();
    timeDisplay.setBrightness(BRIGHTNESS, true);
    timeDisplay.startAnimation(IDLE_ANIMATION, FRAMES(IDLE_ANIMATION), TIME_MS(100));

    tempDisplay.begin();
    tempDisplay.setBrightness(BRIGHTNESS, true);
    tempDisplay.startAnimation(IDLE_ANIMATION, FRAMES(IDLE_ANIMATION), TIME_MS(100));

    Serial.println("Ready.");
}

void loop() {
    web_loop();

    timeDisplay.Animate(true);
    tempDisplay.Animate(true);

    if (!NTPInitialized && (WiFi.status() == WL_CONNECTED && WiFi.getMode() == WIFI_STA)) {
        timeClient.begin();
        timeClient.setTimeOffset(GMT_OFFSET * 3600);
        NTPInitialized = true;
    }

    if (NTPInitialized) {
        bool success = timeClient.update();
        if (success) {
            Serial.printf("NTP Sync Time: %s\n", timeClient.getFormattedTime().c_str());
        }

        time_t now = getLocalTimeDST(timeClient);
        struct tm* localTime = localtime(&now);

        int currentHour = localTime->tm_hour;
        int currentMinute = localTime->tm_min;

        // AM / PM fixes for military time
        if (currentHour == 0 || currentHour == 24) {
            currentHour = 12;
        } else if (currentHour > 12) {
            currentHour -= 12;
        }

        if (currentMinute != lastMinute) {
            timeDisplay.stopAnimation();

            // Every minute update, we need to update the time display.
            timeDisplay.showNumberDec(((currentHour * 100) + (currentMinute)), 0b01000000, false);
        }

        // Update the temperature data every hour
        if (currentHour != lastHour) {
            if (WiFi.status() == WL_CONNECTED && WiFi.getMode() == WIFI_STA) {
                tempDisplay.startAnimation(IDLE_ANIMATION, FRAMES(IDLE_ANIMATION), TIME_MS(100));

                // http://api.open-meteo.com/v1/forecast?latitude=38.4314&longitude=-92.841&hourly=temperature_2m&timezone=America%2FChicago&forecast_days=1&temperature_unit=fahrenheit
                String tz = String(TIMEZONE);
                tz.replace("/", "%2F");

                String serverPath =
                    "http://api.open-meteo.com/v1/forecast?latitude=" + String(LATITUDE)
                    + "&longitude=" + String(LONGITUDE) + "&hourly=temperature_2m&timezone=" + tz
                    + "&forecast_days=1&temperature_unit=" + String(UNIT);

                serverPath.trim();

                String buffer = web_get(serverPath.c_str());
                JsonDocument temperatureDocument;
                DeserializationError error = deserializeJson(temperatureDocument, buffer);
                if (!error) {
                    double temperature =
                        temperatureDocument["hourly"]["temperature_2m"][timeClient.getHours()];
                    Serial.printf("Current Temperature: %.2f\n", temperature);

                    tempDisplay.stopAnimation();

                    tempDisplay.showNumberDec(temperature, 0U, false, 3);
                    tempDisplay.showString("F", 1, 3);
                } else {
                    tempDisplay.stopAnimation();
                    tempDisplay.clear();
                }
            }
        }

        lastHour = currentHour;
        lastMinute = lastMinute;
    }
}