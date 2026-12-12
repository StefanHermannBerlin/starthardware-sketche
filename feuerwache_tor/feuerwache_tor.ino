/*
  Feuerwache, Stufe 3: Das Tor fährt langsam, das Blaulicht blinkt weiter
  Taster drücken: Blaulicht an, Tor fährt auf.
  Noch einmal drücken: Tor fährt zu, Blaulicht aus.
  StartHardware.org
*/

#include <Servo.h>

// Anschlüsse
const int tasterPin = 12;       // Taster zwischen Pin 12 und GND
const int blauLinksPin = 10;    // blaue LED, über 220 Ω nach GND
const int blauRechtsPin = 8;    // blaue LED, über 220 Ω nach GND
const int servoPin = A0;        // Signal des Tor-Servos (A0 geht auch digital)

// Einstellungen
const int torZuWinkel = 0;                  // Grad
const int torAufWinkel = 90;                // Grad
const unsigned long torSchrittZeit = 20;    // ms je Grad: 90 Grad in 1,8 s
const unsigned long blinkZeit = 150;        // ms je Seite
const unsigned long prellZeit = 30;         // ms

// Tor
Servo tor;
int torWinkel = torZuWinkel;    // wo das Tor gerade steht
int torZiel = torZuWinkel;      // wo es hin soll
unsigned long torSeit = 0;

// Blaulicht
bool blaulichtAktiv = false;
bool linksLeuchtet = false;
unsigned long letzterWechsel = 0;

// Taster
int letzterMesswert = HIGH;     // HIGH = offen (INPUT_PULLUP)
int stabilerZustand = HIGH;
unsigned long letzteAenderung = 0;

void setup() {
  pinMode(tasterPin, INPUT_PULLUP);
  pinMode(blauLinksPin, OUTPUT);
  pinMode(blauRechtsPin, OUTPUT);
  tor.write(torZuWinkel);       // Startwinkel vor attach(), damit das Tor nicht ausschlägt
  tor.attach(servoPin);
}

void loop() {
  if (tasterGedrueckt()) {
    if (torZiel == torZuWinkel) {         // Tor ist zu oder fährt zu: aufmachen
      torZiel = torAufWinkel;
      blaulichtAktiv = true;
    } else {                              // sonst zumachen
      torZiel = torZuWinkel;
      blaulichtAktiv = false;
      digitalWrite(blauLinksPin, LOW);
      digitalWrite(blauRechtsPin, LOW);
    }
  }

  torAktualisieren();
  blaulichtAktualisieren();
}

// Ein Grad Richtung Ziel, wenn die Schrittzeit um ist. Kein Warten.
void torAktualisieren() {
  if (torWinkel == torZiel) return;
  if (millis() - torSeit >= torSchrittZeit) {
    torSeit = millis();
    torWinkel += (torZiel > torWinkel) ? 1 : -1;
    tor.write(torWinkel);
  }
}

void blaulichtAktualisieren() {
  if (!blaulichtAktiv) return;
  if (millis() - letzterWechsel >= blinkZeit) {
    letzterWechsel = millis();
    linksLeuchtet = !linksLeuchtet;
    digitalWrite(blauLinksPin, linksLeuchtet ? HIGH : LOW);
    digitalWrite(blauRechtsPin, linksLeuchtet ? LOW : HIGH);
  }
}

// Liefert einmal true, wenn der Taster gedrückt wurde (entprellt).
bool tasterGedrueckt() {
  int messwert = digitalRead(tasterPin);
  if (messwert != letzterMesswert) {
    letzteAenderung = millis();
    letzterMesswert = messwert;
  }
  if (millis() - letzteAenderung > prellZeit && messwert != stabilerZustand) {
    stabilerZustand = messwert;
    return stabilerZustand == LOW;
  }
  return false;
}
