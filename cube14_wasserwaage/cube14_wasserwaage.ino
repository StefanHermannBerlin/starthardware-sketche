// Funduino Cube, Stunde 14: Wasserwaage
// Der Lagesensor MPU6050 (Nr. 12) misst die Erdbeschleunigung in drei Richtungen.
// Daraus berechnet der Sketch, wie schief der Cube steht. Das Display (Nr. 11)
// zeigt den Winkel, die grüne LED (Nr. 1) leuchtet, wenn der Cube gerade liegt.
// Den Sensor liest der Sketch direkt über I2C aus, ohne eigene Bibliothek.
// Bibliothek fürs Display: SSD1306Ascii (Bill Greiman).

#include <Wire.h>
#include "SSD1306Ascii.h"
#include "SSD1306AsciiWire.h"

const uint8_t mpuAdresse = 0x68;   // MPU6050 an I2C, Adresse 0x68
const int ledGruen = 10;
const int ledRot   = 12;
const float toleranz = 2.0;        // bis 2 Grad gilt als gerade

SSD1306AsciiWire oled;

// liest einen 16-Bit-Wert (zwei Bytes) vom Sensor
int16_t leseWert() {
  int16_t hoch = Wire.read();
  int16_t tief = Wire.read();
  return (hoch << 8) | tief;
}

void setup() {
  pinMode(ledGruen, OUTPUT);
  pinMode(ledRot, OUTPUT);
  Wire.begin();

  // MPU6050 aufwecken: Register 0x6B auf 0 setzen
  Wire.beginTransmission(mpuAdresse);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();

  oled.begin(&Adafruit128x64, 0x3C);
  oled.setFont(Adafruit5x7);
  oled.clear();
  oled.println("Wasserwaage");
}

void loop() {
  // Beschleunigung X, Y, Z ab Register 0x3B lesen (6 Bytes)
  Wire.beginTransmission(mpuAdresse);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(mpuAdresse, (uint8_t)6);
  int16_t ax = leseWert();
  int16_t ay = leseWert();
  int16_t az = leseWert();

  // Neigung nach links/rechts und nach vorn/hinten in Grad
  float neigungX = atan2(ay, az) * 180.0 / PI;
  float neigungY = atan2(-ax, az) * 180.0 / PI;

  bool gerade = abs(neigungX) < toleranz && abs(neigungY) < toleranz;
  digitalWrite(ledGruen, gerade);
  digitalWrite(ledRot, !gerade);

  oled.setCursor(0, 2);
  oled.set2X();
  oled.print("X ");
  oled.print(neigungX, 1);
  oled.println("   ");
  oled.print("Y ");
  oled.print(neigungY, 1);
  oled.println("   ");
  oled.set1X();

  delay(200);
}
