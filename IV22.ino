/*
  IV-22 Board
*/

#include <DS3231.h>

// Analog reading
#define LIGHT_SENS_PORT A2
#define TEMP_SENS_PORT A3

// Digital button inputs
#define BUTTON_1_PORT 2
#define BUTTON_2_PORT 3
#define BUTTON_3_PORT 4

// HV5812P pins
#define HV5812_DATA_PORT 11
#define HV5812_STROBE_PORT 10
#define HV5812_BLANK_PORT 9

RTClib myRTC;

DS3231 myRTCRaw;

byte year;
byte month;
byte date;
byte dOW;
byte hour;
byte minute;
byte second;

void getDateStuff(byte& year, byte& month, byte& date, byte& dOW,
                  byte& hour, byte& minute, byte& second) {
    // Call this if you notice something coming in on
    // the serial port. The stuff coming in should be in
    // the order YYMMDDwHHMMSS, with an 'x' at the end.
    boolean gotString = false;
    char inChar;
    byte temp1, temp2;
    char inString[20];
    
    byte j=0;
    while (!gotString) {
        if (Serial.available()) {
            inChar = Serial.read();
            inString[j] = inChar;
            j += 1;
            if (inChar == 'x') {
                gotString = true;
            }
        }
    }
    Serial.println(inString);
    // Read year first
    temp1 = (byte)inString[0] -48;
    temp2 = (byte)inString[1] -48;
    year = temp1*10 + temp2;
    // now month
    temp1 = (byte)inString[2] -48;
    temp2 = (byte)inString[3] -48;
    month = temp1*10 + temp2;
    // now date
    temp1 = (byte)inString[4] -48;
    temp2 = (byte)inString[5] -48;
    date = temp1*10 + temp2;
    // now Day of Week
    dOW = (byte)inString[6] - 48;
    // now hour
    temp1 = (byte)inString[7] -48;
    temp2 = (byte)inString[8] -48;
    hour = temp1*10 + temp2;
    // now minute
    temp1 = (byte)inString[9] -48;
    temp2 = (byte)inString[10] -48;
    minute = temp1*10 + temp2;
    // now second
    temp1 = (byte)inString[11] -48;
    temp2 = (byte)inString[12] -48;
    second = temp1*10 + temp2;
}

void setup() {
  //Initialize serial and wait for port to open:
  Serial.begin(9600);
  while (!Serial) {
    ;  // wait for serial port to connect. Needed for native USB port only
  }

  // Initialize analog ports

  // Init digital ports
  pinMode(BUTTON_1_PORT, INPUT);
  pinMode(BUTTON_2_PORT, INPUT);
  pinMode(BUTTON_3_PORT, INPUT);
  pinMode(HV5812_DATA_PORT, OUTPUT); // HIGH/ON means enabled
  pinMode(HV5812_STROBE_PORT, OUTPUT); // ON/HIGH means the chip should show the current values, LOW/OFF means hold previous values
  pinMode(HV5812_BLANK_PORT, OUTPUT);  // OFF/LOW means all outputs on, ON/HIGH means all outputs off

  Wire.begin();

  //TUBES debug, turn it all on
  digitalWrite(HV5812_BLANK_PORT, LOW);
  digitalWrite(HV5812_STROBE_PORT, HIGH);
  digitalWrite(HV5812_DATA_PORT, HIGH);

  // prints title with ending line break
  Serial.println("hello, world");
}

void loop() {

  int tempRead = analogRead(TEMP_SENS_PORT);
  Serial.print("Temp Voltage: ");
  Serial.print(tempRead);
  int lightRead = analogRead(LIGHT_SENS_PORT);
  Serial.print(", Light Voltage: ");
  Serial.print(lightRead);
  int button1 = digitalRead(BUTTON_1_PORT);
  Serial.print(", B1: ");
  Serial.print(button1);
  int button2 = digitalRead(BUTTON_2_PORT);
  Serial.print(", B2: ");
  Serial.print(button2);
  int button3 = digitalRead(BUTTON_3_PORT);
  Serial.print(", B3: ");
  Serial.print(button3);

  DateTime now = myRTC.now();
    
  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.print(now.day(), DEC);
  Serial.print(' ');
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  Serial.print(now.second(), DEC);
  Serial.print("");
  
  Serial.print(" since midnight 1/1/1970 = ");
  Serial.print(now.unixtime());
  Serial.print("s = ");
  Serial.print(now.unixtime() / 86400L);
  Serial.println("d");

  // If something is coming in on the serial line, it's
  // a time correction so set the clock accordingly.
  if (Serial.available()) {
      getDateStuff(year, month, date, dOW, hour, minute, second);
      
      myRTCRaw.setClockMode(true);  // set to 24h
      //setClockMode(true); // set to 12h
      
      myRTCRaw.setYear(year);
      myRTCRaw.setMonth(month);
      myRTCRaw.setDate(date);
      myRTCRaw.setDoW(dOW);
      myRTCRaw.setHour(hour);
      myRTCRaw.setMinute(minute);
      myRTCRaw.setSecond(second);
      
      // Test of alarm functions
      // set A1 to one minute past the time we just set the clock
      // on current day of week.
      myRTCRaw.setA1Time(dOW, hour, minute+1, second, 0x0, true,
                      false, false);
      // set A2 to two minutes past, on current day of month.
      myRTCRaw.setA2Time(date, hour, minute+2, 0x0, false, false,
                      false);
      // Turn on both alarms, with external interrupt
      myRTCRaw.turnOnAlarm(1);
      myRTCRaw.turnOnAlarm(2);
      
  }
  delay(1000);

}
