#include <Arduino.h>
#include "sunCalendar.h"
#include <EEPROM.h>

sunSchedule scheduleList[6];   // the one real definition

void setSunCalendar() {
    scheduleList[0] = {JAN,  {135,160,185,185,210,235,235,235,235,235,235,110}};
    scheduleList[1] = {MAR,  {135,135,160,185,210,235,260,260,285,285,285,110}};
    scheduleList[2] = {MAY,  {110,135,160,185,210,235,260,260,285,285,310,85}};
    scheduleList[3] = {JULY, {135,135,160,185,210,235,260,260,285,285,285,110}};
    scheduleList[4] = {SEPT, {135,160,185,185,210,235,235,235,235,235,235,110}};
    scheduleList[5] = {NOV,  {160,160,185,185,210,210,235,235,235,235,235,135}};
}

void updateSunEEPROM(sunSchedule list[6]) {
    int addr = 0;
    for (int i = 0; i < 6; i++) {
        EEPROM.put(addr, list[i]);
        addr += sizeof(sunSchedule);
    }
}

void getSunEEPROM(sunSchedule list[6]) {
    int addr = 0;
    for (int i = 0; i < 6; i++) {
        EEPROM.get(addr, list[i]);
        addr += sizeof(sunSchedule);
    }
}