#pragma once

#include <NTPClient.h>
#include <time.h>

// Check if DST is active (US rules: second Sunday in March → first Sunday in November)
inline bool isDST(int year, int month, int day, int wday) {
    // Month: 1–12
    // Weekday: 0 = Sunday -- 6 = Saturday

    if (month < 3 || month > 11) {
        return false;  // Jan/Feb, & Dec = No DST
    }
    if (month > 3 && month < 11) {
        return true;  // Apr -> Oct = Always DST
    }

    if (month == 3) {
        // Get the weekday of March 1st
        int marchFirstWday = (wday - ((day - 1) % 7) + 7) % 7;
        int secondSunday = (7 - marchFirstWday) % 7 + 8;  // Date of 2nd Sunday of March
        return day >= secondSunday;
    }

    if (month == 11) {
        // Get the first weekday of Nov 1st
        int novFirstWday = (wday - ((day - 1) % 7) + 7) % 7;
        int firstSunday = (7 - novFirstWday) % 7 + 1;  // Date of 1st Sunday in Nov
        return day < firstSunday;                      // Before first Sunday = still DST
    }

    return false;  // shouldn't reach here
}

// Return adjusted local time_t considering DST
inline time_t getLocalTimeDST(NTPClient& timeClient) {
    time_t raw = timeClient.getEpochTime();

    struct tm* timeinfo = gmtime(&raw);
    int year = timeinfo->tm_year + 1900;
    int month = timeinfo->tm_mon + 1;
    int day = timeinfo->tm_mday;
    int wday = timeinfo->tm_wday;

    if (isDST(year, month, day, wday)) {
        raw += 3600;  // add 1 hour for DST
    }

    return raw;
}
