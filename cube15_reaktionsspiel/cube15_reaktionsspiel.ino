// Funduino Cube, Stunde 15, Beispielprojekt: Reaktionsspiel
// Nach einer zufälligen Wartezeit geht die rote LED (Nr. 1) an.
// Wer schnell den Taster (Nr. 2) drückt, sieht seine Reaktionszeit auf dem Display (Nr. 11).
// Wer zu früh drückt, hört einen tiefen Ton (Nr. 4).
// Bibliothek: SSD1306Ascii (Bill Greiman).

#include <Wire.h>
#include "SSD1306Ascii.h"
#include "SSD1306AsciiWire.h"

const int ledRot       = 12;
const int ledGruen     = 10;
const int taster       = 9;
const int lautsprecher = 7;

SSD1306AsciiWire oled;

void zeige(const char* zeile1, long zahl) {
  oled.clear();
  oled.set1X();
  oled.println(zeile1);
  if (zahl >= 0) {
    oled.set2X();
    oled.print(zahl);
    oled.println(" ms");
  }
}

void warteAufLoslassen() {
  while (digitalRead(taster) == HIGH) {
    delay(10);
  }
  delay(50);
}

void setup() {
  pinMode(ledRot, OUTPUT);
  pinMode(ledGruen, OUTPUT);
  pinMode(taster, INPUT);
  Wire.begin();
  oled.begin(&Adafruit128x64, 0x3C);
  oled.setFont(Adafruit5x7);
}

void loop() {
  zeige("Taster: neue Runde", -1);
  digitalWrite(ledGruen, HIGH);
  while (digitalRead(taster) == LOW) {   // warten auf den Start
    delay(10);
  }
  randomSeed(micros());   // der Zeitpunkt des Drückens ist nie gleich: so ist jede Runde anders
  warteAufLoslassen();
  digitalWrite(ledGruen, LOW);
  zeige("Achtung ...", -1);

  // zufällige Wartezeit 2 bis 5 Sekunden, dabei auf Frühstart achten
  unsigned long start = millis();
  unsigned long warten = random(2000, 5000);
  while (millis() - start < warten) {
    if (digitalRead(taster) == HIGH) {
      tone(lautsprecher, 200, 400);
      zeige("Zu frueh!", -1);
      warteAufLoslassen();
      delay(1500);
      return;   // Runde abbrechen, loop() beginnt von vorn
    }
  }

  digitalWrite(ledRot, HIGH);
  unsigned long anZeit = millis();
  while (digitalRead(taster) == LOW) {
    delay(1);
  }
  long reaktion = millis() - anZeit;
  digitalWrite(ledRot, LOW);
  zeige("Reaktionszeit:", reaktion);
  warteAufLoslassen();
  delay(1500);
}
