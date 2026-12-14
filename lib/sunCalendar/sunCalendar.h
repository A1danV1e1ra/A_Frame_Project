#ifndef sunCalendar_h
#define sunCalendar_h

#include <Arduino.h>

struct sunSchedule {
    uint8_t Month;
    uint16_t angle[12];
};

enum month {
    JAN = 1, FEB, MAR, APR, MAY, JUNE, JULY, AUG, SEPT, OCTOBER, NOV, DECEMBER
};

extern sunSchedule scheduleList[6];   // declaration only

void setSunCalendar();
void updateSunEEPROM(sunSchedule list[6]);
void getSunEEPROM(sunSchedule list[6]);

#endif