/*
  Feuerwache, Stufe 2: Jedes Licht hat seine eigene Uhr
  Zwei Blaulichter blitzen doppelt, abwechselnd links und rechts.
  Ein Druck auf den Taster schaltet ein, der nächste wieder aus.
  StartHardware.org
*/

// Anschlüsse
const int tasterPin = 12;       // Taster zwischen Pin 12 und GND
const int blauLinksPin = 10;    // blaue LED, über 220 Ω nach GND
const int blauRechtsPin = 8;    // blaue LED, über 220 Ω nach GND

// Einstellungen
const unsigned long prellZeit = 30;   // ms

// Doppelblitz: an, aus, an, aus (ms). Gerade Schritte leuchten.
const unsigned long blitzMuster[] = {40, 60, 40, 360};
const int musterLaenge = 4;

// Ein Blaulicht weiß selbst, wo es im Muster steht und seit wann.
struct Blaulicht {
  int pin;
  int schritt;                 // Stelle im Blitzmuster
  unsigned long seit;          // wann dieser Schritt begonnen hat
};

Blaulicht links = {blauLinksPin, 0, 0};
Blaulicht rechts = {blauRechtsPin, 0, 0};
bool blaulichtAktiv = false;

// Taster
int letzterMesswert = HIGH;     // HIGH = offen (INPUT_PULLUP)
int stabilerZustand = HIGH;
unsigned long letzteAenderung = 0;

void setup() {
  pinMode(tasterPin, INPUT_PULLUP);
  pinMode(blauLinksPin, OUTPUT);
  pinMode(blauRechtsPin, OUTPUT);
}

void loop() {
  if (tasterGedrueckt()) {
    if (blaulichtAktiv) blaulichtStoppen();
    else blaulichtStarten();
  }

  if (blaulichtAktiv) {
    blaulichtSchritt(links);    // dieselbe Funktion für beide Seiten
    blaulichtSchritt(rechts);
  }
}

void blaulichtStarten() {
  unsigned long jetzt = millis();
  links.schritt = 0;                 // links blitzt sofort
  links.seit = jetzt;
  rechts.schritt = 3;                // rechts steht mitten in der langen Pause:
  rechts.seit = jetzt - 110;         // 110 von 360 ms sind schon um, es blitzt nach 250 ms
  digitalWrite(links.pin, HIGH);
  digitalWrite(rechts.pin, LOW);
  blaulichtAktiv = true;
}

void blaulichtStoppen() {
  blaulichtAktiv = false;
  digitalWrite(links.pin, LOW);
  digitalWrite(rechts.pin, LOW);
}

// Ist der aktuelle Schritt vorbei? Dann zum nächsten und die LED passend schalten.
void blaulichtSchritt(Blaulicht &b) {
  if (millis() - b.seit >= blitzMuster[b.schritt]) {
    b.seit += blitzMuster[b.schritt];          // so bleibt der Takt genau
    b.schritt = (b.schritt + 1) % musterLaenge;
    digitalWrite(b.pin, b.schritt % 2 == 0 ? HIGH : LOW);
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
