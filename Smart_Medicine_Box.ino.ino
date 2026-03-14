#include <Wire.h>
#include <RTClib.h>
#include <LiquidCrystal_I2C.h>
#include "HX711.h"

// 1. Initialize Modules
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2);
HX711 scale;

// 2. Pin Definitions (For your friend to wire up)
const int buzzerPin = 8;
const int irSensorPin = 9;      // Sensor 1: Lid
const int trigPin = 10;         // Sensor 2: Ultrasonic Trig
const int echoPin = 11;         // Sensor 2: Ultrasonic Echo
const int loadcellDout = 2;     // Sensor 3: Load Cell DT
const int loadcellSck = 3;      // Sensor 3: Load Cell SCK
// Sensor 4: RTC (Uses SDA/SCL pins A4/A5)

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  rtc.begin();
  scale.begin(loadcellDout, loadcellSck);
  
  pinMode(buzzerPin, OUTPUT);
  pinMode(irSensorPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  lcd.setCursor(0,0);
  lcd.print("PES SMART BOX");
  delay(2000);
}

void loop() {
  DateTime now = rtc.now();
  
  // Logic: Check if it's 8:00 AM
  if (now.hour() == 8 && now.minute() == 0) {
    triggerAlert();
  }

  // Monitor Sensors for GitHub Debugging
  long distance = getDistance();
  float weight = scale.get_units(5);

  delay(1000);
}

void triggerAlert() {
  lcd.clear();
  lcd.print("TAKE MEDICINE!");
  digitalWrite(buzzerPin, HIGH);
  
  // Wait until IR sensor detects lid open OR weight changes
  while(digitalRead(irSensorPin) == HIGH) {
    // Keep buzzing until lid is opened
  }
  
  digitalWrite(buzzerPin, LOW);
  lcd.clear();
  lcd.print("Lid Opened...");
  delay(3000);
}

long getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  return pulseIn(echoPin, HIGH) * 0.034 / 2;
}