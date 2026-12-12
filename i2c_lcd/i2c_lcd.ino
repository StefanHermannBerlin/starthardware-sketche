#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   // Adresse 0x27, 16 Zeichen, 2 Zeilen

void setup() {
  lcd.init();          // Display starten
  lcd.backlight();     // Hintergrundbeleuchtung an
  lcd.print("hello, world!");
}

void loop() {
  lcd.setCursor(0, 1);
  lcd.print(millis() / 1000);
}
