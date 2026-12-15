// Funduino Cube, Stunde 13, Teil 2: LEDs per Fernbedienung schalten
// Taste 1, 2, 3 schalten die rote, gelbe und grüne LED (Nr. 1) um, Taste 0 schaltet alle aus.
// Die Codes stehen unten in der Codetabelle. Trage die Werte ein, die cube13_codes
// für deine Fernbedienung anzeigt.
// Bibliothek: IRremote (shirriff, z3t0, ArminJo), Version 4.x.

#include <IRremote.hpp>

const int irPin    = 2;    // IR-Empfänger an D2
const int ledRot   = 12;
const int ledGelb  = 11;
const int ledGruen = 10;

// Codetabelle: -1 heißt "noch nicht eingetragen"
const int CODE_TASTE_1 = -1;
const int CODE_TASTE_2 = -1;
const int CODE_TASTE_3 = -1;
const int CODE_TASTE_0 = -1;

// LED umschalten: aus wird an, an wird aus
void umschalten(int pin) {
  digitalWrite(pin, !digitalRead(pin));
}

void setup() {
  pinMode(ledRot, OUTPUT);
  pinMode(ledGelb, OUTPUT);
  pinMode(ledGruen, OUTPUT);
  Serial.begin(9600);
  IrReceiver.begin(irPin, ENABLE_LED_FEEDBACK);
}

void loop() {
  if (IrReceiver.decode()) {
    bool wiederholung = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;
    int code = IrReceiver.decodedIRData.command;
    IrReceiver.resume();

    if (!wiederholung) {
      Serial.println(code);
      if (code == CODE_TASTE_1) {
        umschalten(ledRot);
      } else if (code == CODE_TASTE_2) {
        umschalten(ledGelb);
      } else if (code == CODE_TASTE_3) {
        umschalten(ledGruen);
      } else if (code == CODE_TASTE_0) {
        digitalWrite(ledRot, LOW);
        digitalWrite(ledGelb, LOW);
        digitalWrite(ledGruen, LOW);
      }
    }
  }
}
