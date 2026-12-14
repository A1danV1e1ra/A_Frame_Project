#include <Arduino.h>
#include <EEPROM.h>
#include <RTClib.h>
#include <QMC5883LCompass.h>


#include "sunCalendar.h"

// put function declarations here:

//Setting up rtc object and relevant variables
RTC_DS3231 rtc;
char daysOfTheWeek[7][12] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

//Setting up QMC
QMC5883LCompass compass;


void setup() {
  // put your setup code here, to run once:
  setSunCalendar();
  Serial.begin(9600);
  Serial.println("Code Start now");

  //Initializing the RTC, object made outside scope
  if (! rtc.begin()) {
    Serial.println("Couldn't find RTC");
    Serial.flush();
    while (1) delay(10);
  }
  if (rtc.lostPower()) {
    Serial.println("RTC lost power, let's set the time!");
    // When time needs to be set on a new device, or after a power loss, the
    // following line sets the RTC to the date & time this sketch was compiled
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
    // This line sets the RTC with an explicit date & time, for example to set
    // January 21, 2014 at 3am you would call:
    // rtc.adjust(DateTime(2014, 1, 21, 3, 0, 0));
  }

  //Initialize the compass
  compass.init();


  //rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));

// Clear the EEPROM
/*
  for (int i = 0 ; i < EEPROM.length() ; i++) {
    EEPROM.write(i, 0);
  }
*/

  //This code is what populated the EEPROM
  //updateSunEEPROM(scheduleList);
    // To fill the scheduleList in the future  
  
  getSunEEPROM(scheduleList);

  Serial.println("Data within EEPROM");

  for (int i = 0; i<5;i++){
    Serial.print("Month: ");
    Serial.println(scheduleList[i].Month);
    Serial.print("Angles: ");
    for (int j = 0; j<12;j++){
      Serial.print(scheduleList[i].angle[j]);
      Serial.print(", ");
    }
    Serial.println();
    
  }  


}

void loop() {
  // put your main code here, to run repeatedly:
  //Test -> Display the contents :)
  delay(250); //comment this out later or reduce delay

  DateTime now = rtc.now();

  Serial.println("Date and Time on RTC: ");
  
  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.print(now.day(), DEC);
  Serial.print(" (");
  Serial.print(daysOfTheWeek[now.dayOfTheWeek()]);
  Serial.print(") ");
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  Serial.print(now.second(), DEC);
  Serial.println();

  

  }

// put function definitions here:
