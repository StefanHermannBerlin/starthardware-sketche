/*
  Feuerwache mit Zustandsautomat
  Taster drücken: Blaulicht und Sirene starten, das Tor fährt langsam auf.
  Nach der Ausfahrt gehen Licht und Sirene aus, das Tor schließt.
  Ein Druck während des Einsatzes bricht ab.
  Der Serielle Monitor (9600 Baud) zeigt jeden Zustandswechsel.
  StartHardware.org
*/

#include <Servo.h>

// Anschlüsse
const int tasterPin = 12;       // Taster zwischen Pin 12 und GND
const int blauLinksPin = 10;    // blaue LED, über 220 Ω nach GND
const int blauRechtsPin = 8;    // blaue LED, über 220 Ω nach GND
const int piezoPin = 2;         // passiver Piezo, über 100 Ω nach GND
const int servoPin = A0;        // Signal des Tor-Servos (A0 geht auch digital)

// Einstellungen
const int torZuWinkel = 0;                   // Grad
const int torAufWinkel = 90;                 // Grad
const unsigned long torSchrittZeit = 20;     // ms je Grad: 90 Grad in 1,8 s
const unsigned long vorlaufZeit = 3000;      // ms Alarm, bis das Tor aufgeht
const unsigned long ausfahrZeit = 15000;     // ms Tor offen, Fahrzeug fährt aus
const unsigned int sireneTief = 440;         // Hz
const unsigned int sireneHoch = 585;         // Hz
const unsigned long sireneTonZeit = 700;     // ms je Ton
const unsigned long prellZeit = 30;          // ms

// Doppelblitz: an, aus, an, aus (ms). Gerade Schritte leuchten.
const unsigned long blitzMuster[] = {40, 60, 40, 360};
const int musterLaenge = 4;

// ---------- Zustände ----------

enum Zustand { RUHE, ALARM, TOR_AUF, AUSFAHRT, TOR_ZU };
const char* const zustandName[] = {"RUHE", "ALARM", "TOR_AUF", "AUSFAHRT", "TOR_ZU"};

Zustand zustand = RUHE;
unsigned long zustandSeit = 0;               // wann der Zustand begonnen hat

// ---------- Blaulicht: jede Seite hat ihre eigene Uhr ----------

struct Blaulicht {
  int pin;
  int schritt;                 // Stelle im Blitzmuster
  unsigned long seit;          // wann dieser Schritt begonnen hat
};

Blaulicht links = {blauLinksPin, 0, 0};
Blaulicht rechts = {blauRechtsPin, 0, 0};
bool blaulichtAktiv = false;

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

void blaulichtSchritt(Blaulicht &b) {
  if (millis() - b.seit >= blitzMuster[b.schritt]) {
    b.seit += blitzMuster[b.schritt];          // so bleibt der Takt genau
    b.schritt = (b.schritt + 1) % musterLaenge;
    digitalWrite(b.pin, b.schritt % 2 == 0 ? HIGH : LOW);
  }
}

void blaulichtAktualisieren() {
  if (!blaulichtAktiv) return;
  blaulichtSchritt(links);
  blaulichtSchritt(rechts);
}

// ---------- Sirene ----------

bool sireneAktiv = false;
bool sireneHochAn = false;
unsigned long sireneSeit = 0;

void sireneStarten() {
  sireneAktiv = true;
  sireneHochAn = false;
  sireneSeit = millis();
  tone(piezoPin, sireneTief);
}

void sireneStoppen() {
  sireneAktiv = false;
  noTone(piezoPin);
}

void sireneAktualisieren() {
  if (!sireneAktiv) return;
  if (millis() - sireneSeit >= sireneTonZeit) {
    sireneSeit += sireneTonZeit;
    sireneHochAn = !sireneHochAn;
    tone(piezoPin, sireneHochAn ? sireneHoch : sireneTief);
  }
}

// ---------- Tor ----------

Servo tor;
int torWinkel = torZuWinkel;     // wo das Tor gerade steht
int torZiel = torZuWinkel;       // wo es hin soll
unsigned long torSeit = 0;

void torAktualisieren() {
  if (torWinkel == torZiel) return;
  if (millis() - torSeit >= torSchrittZeit) {
    torSeit = millis();
    torWinkel += (torZiel > torWinkel) ? 1 : -1;   // ein Grad Richtung Ziel
    tor.write(torWinkel);
  }
}

bool torAmZiel() {
  return torWinkel == torZiel;
}

// ---------- Taster ----------

int letzterMesswert = HIGH;      // HIGH = offen (INPUT_PULLUP)
int stabilerZustand = HIGH;
unsigned long letzteAenderung = 0;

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

// ---------- Zustandsautomat ----------

// Wechselt den Zustand. Was beim Betreten einmal passieren soll, steht hier.
void wechsleZu(Zustand neu) {
  zustand = neu;
  zustandSeit = millis();
  Serial.print(F("Zustand: "));
  Serial.println(zustandName[neu]);

  switch (neu) {
    case RUHE:
      break;
    case ALARM:
      blaulichtStarten();
      sireneStarten();
      break;
    case TOR_AUF:
      torZiel = torAufWinkel;
      break;
    case AUSFAHRT:
      break;
    case TOR_ZU:
      blaulichtStoppen();
      sireneStoppen();
      torZiel = torZuWinkel;
      break;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(tasterPin, INPUT_PULLUP);
  pinMode(blauLinksPin, OUTPUT);
  pinMode(blauRechtsPin, OUTPUT);
  tor.write(torZuWinkel);        // Startwinkel vor attach(), damit das Tor nicht ausschlägt
  tor.attach(servoPin);
  wechsleZu(RUHE);
}

void loop() {
  bool gedrueckt = tasterGedrueckt();
  unsigned long imZustand = millis() - zustandSeit;   // wie lange schon

  // Wann geht es weiter? Jeder Zustand prüft nur seine eigene Bedingung.
  switch (zustand) {
    case RUHE:
      if (gedrueckt) wechsleZu(ALARM);
      break;
    case ALARM:
      if (gedrueckt) wechsleZu(TOR_ZU);                    // Abbruch
      else if (imZustand >= vorlaufZeit) wechsleZu(TOR_AUF);
      break;
    case TOR_AUF:
      if (gedrueckt) wechsleZu(TOR_ZU);
      else if (torAmZiel()) wechsleZu(AUSFAHRT);
      break;
    case AUSFAHRT:
      if (gedrueckt || imZustand >= ausfahrZeit) wechsleZu(TOR_ZU);
      break;
    case TOR_ZU:
      if (torAmZiel()) wechsleZu(RUHE);
      break;
  }

  // Alles, was gleichzeitig läuft, bekommt bei jedem Durchlauf einen Moment.
  blaulichtAktualisieren();
  sireneAktualisieren();
  torAktualisieren();
}
