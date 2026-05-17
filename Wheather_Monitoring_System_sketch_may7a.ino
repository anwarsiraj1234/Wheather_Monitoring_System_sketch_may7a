/* 
 * Project: Smart Weather Monitoring System - EnviroSense Digital
 * Credits: Sir Anwar Siraj // DS & AI Robotics
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SFE_BMP180.h>

// Sea level pressure reference (hPa) for accurate altitude calculation
#define SEA_LEVEL_PRESSURE 1013.25 

LiquidCrystal_I2C lcd(0x27, 16, 2); 
SFE_BMP180 bmp;

void setup() {
  Serial.begin(9600);
  
  // Use .begin() for compatibility with your library version
  lcd.begin(); 
  lcd.backlight();

  // --- STARTUP ANIMATION & CREDITS ---
  lcd.setCursor(0, 0);
  lcd.print("Smart Weather");
  lcd.setCursor(0, 1);
  lcd.print("Monitoring Sys");
  delay(2500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("EnviroSense");
  lcd.setCursor(0, 1);
  lcd.print("Digital 🌿");
  delay(2500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Made By:");
  lcd.setCursor(0, 1);
  lcd.print("Sir Anwar Siraj");
  delay(2500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DS & AI");
  lcd.setCursor(0, 1);
  lcd.print("Robotics");
  delay(2500);

  // Initialize BMP180 Sensor
  if (bmp.begin()) {
    lcd.clear();
    lcd.print("System Online");
    delay(1500);
  } else {
    lcd.clear();
    lcd.print("Sensor Error!");
    while (1); // Stop if sensor is missing
  }
}

void loop() {
  char status;
  double T, P, a;

  // 1. Get Temperature (Required for Pressure Correction)
  status = bmp.startTemperature();
  if (status != 0) {
    delay(status);
    status = bmp.getTemperature(T);
    
    if (status != 0) {
      // 2. Get Pressure
      status = bmp.startPressure(3);
      if (status != 0) {
        delay(status);
        status = bmp.getPressure(P, T);
        
        if (status != 0) {
          // 3. Dynamic Altitude Calculation
          // Uses current pressure vs sea level baseline for accuracy
          a = bmp.altitude(P, SEA_LEVEL_PRESSURE);

          // --- DISPLAY SEQUENCE ---

          // Screen 1: Temperature
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("> TEMPERATURE");
          lcd.setCursor(0, 1);
          lcd.print("Value: ");
          lcd.print(T, 1);
          lcd.print((char)223); // Degree symbol
          lcd.print("C");
          delay(3000);

          // Screen 2: Pressure
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("> AIR PRESSURE");
          lcd.setCursor(0, 1);
          lcd.print(P, 1);
          lcd.print(" hPa");
          delay(3000);

          // Screen 3: Altitude
          lcd.clear();
          lcd.setCursor(0, 0);
          lcd.print("> ALTITUDE");
          lcd.setCursor(0, 1);
          lcd.print(a, 1);
          lcd.print(" Meters");
          delay(3000);
          
          // Debug to Serial Monitor
          Serial.print("Temp: "); Serial.print(T);
          Serial.print(" C, Pressure: "); Serial.print(P);
          Serial.print(" hPa, Altitude: "); Serial.print(a);
          Serial.println(" m");
        }
      }
    }
  }
}