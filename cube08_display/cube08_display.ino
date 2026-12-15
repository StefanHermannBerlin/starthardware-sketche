// Funduino Cube, Stunde 8: Texte und Werte auf dem Display
// Das OLED-Display (Nr. 11, 128 x 64 Pixel, I2C-Adresse 0x3C) zeigt eine
// Überschrift und den aktuellen Wert des Potentiometers (Nr. 10).
// Bibliothek: SSD1306Ascii von Bill Greiman (Bibliotheksverwalter: "SSD1306Ascii").

#include <Wire.h>
#include "SSD1306Ascii.h"
#include "SSD1306AsciiWire.h"

const int poti = A6;              // Potentiometer an A6
const uint8_t displayAdresse = 0x3C;

SSD1306AsciiWire oled;

void setup() {
  Wire.begin();
  oled.begin(&Adafruit128x64, displayAdresse);
  oled.setFont(Adafruit5x7);
  oled.clear();
  oled.println("Funduino Cube");
  oled.println("Drehregler:");
}

void loop() {
  int wert = analogRead(poti);

  oled.setCursor(0, 3);           // Spalte 0 (Pixel), Zeile 3 (je 8 Pixel hoch)
  oled.set2X();                   // doppelt große Schrift
  oled.print(wert);
  oled.print("    ");             // alte Ziffern überschreiben
  oled.set1X();

  delay(100);
}
