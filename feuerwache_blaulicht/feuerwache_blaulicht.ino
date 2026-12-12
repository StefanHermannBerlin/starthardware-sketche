/*
  Feuerwache, Stufe 1: Blaulicht ohne delay()
  Ein Druck auf den Taster schaltet das Blaulicht ein, der nächste wieder aus.
  Der Taster wirkt sofort, auch mitten im Blinken.
  StartHardware.org
*/

// Anschlüsse
const int tasterPin = 12;       // Taster zwischen Pin 12 und GND
const int blauLinksPin = 10;    // blaue LED, über 220 Ω nach GND
const int blauRechtsPin = 8;    // blaue LED, über 220 Ω nach GND

// Einstellungen
const unsigned long blinkZeit = 150;   // Millisekunden je Seite
const unsigned long prellZeit = 30;    // Millisekunden, bis der Taster ruhig ist

// Blaulicht
bool blaulichtAn = false;
bool linksLeuchtet = false;
unsigned long letzterWechsel = 0;      // wann die Seiten zuletzt gewechselt haben

// Taster
int letzterMesswert = HIGH;            // HIGH = offen (INPUT_PULLUP)
int stabilerZustand = HIGH;
unsigned long letzteAenderung = 0;

void setup() {
  pinMode(tasterPin, INPUT_PULLUP);
  pinMode(blauLinksPin, OUTPUT);
  pinMode(blauRechtsPin, OUTPUT);
}

void loop() {
  if (tasterGedrueckt()) {
    blaulichtAn = !blaulichtAn;
    if (!blaulichtAn) {                // ausgeschaltet: beide LEDs aus
      digitalWrite(blauLinksPin, LOW);
      digitalWrite(blauRechtsPin, LOW);
    }
  }

  // Ist die Blinkzeit um? Dann Seite wechseln. Sonst sofort weiter.
  if (blaulichtAn && millis() - letzterWechsel >= blinkZeit) {
    letzterWechsel = millis();
    linksLeuchtet = !linksLeuchtet;
    digitalWrite(blauLinksPin, linksLeuchtet ? HIGH : LOW);
    digitalWrite(blauRechtsPin, linksLeuchtet ? LOW : HIGH);
  }
}

// Liefert einmal true, wenn der Taster gedrückt wurde (entprellt).
bool tasterGedrueckt() {
  int messwert = digitalRead(tasterPin);
  if (messwert != letzterMesswert) {   // Kontakt hat sich bewegt
    letzteAenderung = millis();
    letzterMesswert = messwert;
  }
  if (millis() - letzteAenderung > prellZeit && messwert != stabilerZustand) {
    stabilerZustand = messwert;        // Zustand ist jetzt sicher
    return stabilerZustand == LOW;     // nur beim Drücken, nicht beim Loslassen
  }
  return false;
}
