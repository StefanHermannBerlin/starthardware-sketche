/*
  Bahnübergang 2.0 für die Modellbahn
  - zwei Schranken, langsam und ruckfrei (MobaTools)
  - Züge aus beiden Richtungen, ein Sensor links und einer rechts
  - Schranken öffnen erst, wenn der Zug ganz durch ist (Nachlaufzeit gegen Wagenlücken)
  - Blinklicht und Glocke laufen weiter, während die Schranken fahren
  Der Serielle Monitor (9600 Baud) zeigt jeden Zustandswechsel.
  StartHardware.org
*/

#include <MobaTools.h>

// Anschlüsse
const int sensorLinksPin = 2;     // Sensor links vom Übergang, LOW = belegt (Lichtschranke oder Reedkontakt nach GND)
const int sensorRechtsPin = 3;    // Sensor rechts vom Übergang, LOW = belegt
const int lichtLinksPin = 5;      // rote LED, über 220 Ω nach GND
const int lichtRechtsPin = 6;     // rote LED, über 220 Ω nach GND
const int glockePin = 8;          // passiver Piezo, über 100 Ω nach GND
const int schranke1Pin = 9;       // Signal Schranke 1
const int schranke2Pin = 10;      // Signal Schranke 2

// Schranken: Winkel für auf und zu. Ist ein Servo spiegelverkehrt eingebaut, Winkel tauschen.
const int schranke1Auf = 90;
const int schranke1Zu = 0;
const int schranke2Auf = 0;
const int schranke2Zu = 90;
const unsigned int schrankenZeit180 = 8000;   // ms für 180 Grad, 90 Grad dauern also 4 s

// Zeiten
const unsigned long vorwarnZeit = 3000;       // ms Blinken, bevor sich die Schranken senken
const unsigned long nachlaufZeit = 3000;      // ms, die beide Sensoren frei sein müssen
const unsigned long notOeffnenZeit = 60000;   // ms ohne Zug am Ausfahrsensor: trotzdem öffnen
const unsigned long blinkZeit = 500;          // ms an, ms aus
const bool wechselblinken = false;            // false: beide Lichter gleich, true: im Wechsel
const unsigned int glockeTon = 1800;          // Hz
const unsigned long glockeTakt = 300;         // ms von Schlag zu Schlag
const unsigned long glockeSchlag = 30;        // ms Tonlänge

// ---------- Zustände ----------

enum Zustand { RUHE, VORWARNUNG, SCHLIESSEN, GESCHLOSSEN, OEFFNEN };
const char* const zustandName[] = {"RUHE", "VORWARNUNG", "SCHLIESSEN", "GESCHLOSSEN", "OEFFNEN"};

Zustand zustand = RUHE;
unsigned long zustandSeit = 0;

// ---------- Zug verfolgen ----------

int ausfahrSensorPin = sensorRechtsPin;   // der Sensor auf der anderen Seite
bool ausfahrtGesehen = false;             // war der Zug schon am Ausfahrsensor?
unsigned long zuletztBelegt = 0;          // wann zuletzt ein Sensor belegt war

bool belegt(int pin) {
  return digitalRead(pin) == LOW;
}

void zugBeobachten() {
  bool links = belegt(sensorLinksPin);
  bool rechts = belegt(sensorRechtsPin);
  if (links || rechts) zuletztBelegt = millis();
  if (belegt(ausfahrSensorPin)) ausfahrtGesehen = true;
}

bool zugDurch() {
  bool frei = !belegt(sensorLinksPin) && !belegt(sensorRechtsPin);
  return ausfahrtGesehen && frei && millis() - zuletztBelegt >= nachlaufZeit;
}

// Merkt sich, aus welcher Richtung der Zug kommt.
void zugKommt() {
  ausfahrSensorPin = belegt(sensorLinksPin) ? sensorRechtsPin : sensorLinksPin;
  ausfahrtGesehen = false;
  zuletztBelegt = millis();
}

// ---------- Blinklicht ----------

bool blinkAktiv = false;
bool blinkPhase = false;
unsigned long blinkSeit = 0;

void blinkStarten() {
  if (blinkAktiv) return;
  blinkAktiv = true;
  blinkPhase = true;
  blinkSeit = millis();
  digitalWrite(lichtLinksPin, HIGH);
  digitalWrite(lichtRechtsPin, wechselblinken ? LOW : HIGH);
}

void blinkStoppen() {
  blinkAktiv = false;
  digitalWrite(lichtLinksPin, LOW);
  digitalWrite(lichtRechtsPin, LOW);
}

void blinkAktualisieren() {
  if (!blinkAktiv) return;
  if (millis() - blinkSeit >= blinkZeit) {
    blinkSeit += blinkZeit;
    blinkPhase = !blinkPhase;
    digitalWrite(lichtLinksPin, blinkPhase ? HIGH : LOW);
    bool rechtsAn = wechselblinken ? !blinkPhase : blinkPhase;
    digitalWrite(lichtRechtsPin, rechtsAn ? HIGH : LOW);
  }
}

// ---------- Glocke ----------

bool glockeAktiv = false;
unsigned long glockeSeit = 0;

void glockeStarten() {
  if (glockeAktiv) return;
  glockeAktiv = true;
  glockeSeit = millis();
  tone(glockePin, glockeTon, glockeSchlag);
}

void glockeStoppen() {
  glockeAktiv = false;
  noTone(glockePin);
}

void glockeAktualisieren() {
  if (!glockeAktiv) return;
  if (millis() - glockeSeit >= glockeTakt) {
    glockeSeit += glockeTakt;
    tone(glockePin, glockeTon, glockeSchlag);   // tone() mit Dauer: der Ton endet von selbst
  }
}

// ---------- Schranken ----------

MoToServo schranke1;
MoToServo schranke2;

void schrankenZu() {
  schranke1.write(schranke1Zu);
  schranke2.write(schranke2Zu);
}

void schrankenAuf() {
  schranke1.write(schranke1Auf);
  schranke2.write(schranke2Auf);
}

bool schrankenStehen() {
  return schranke1.moving() == 0 && schranke2.moving() == 0;
}

// ---------- Zustandsautomat ----------

void wechsleZu(Zustand neu) {
  zustand = neu;
  zustandSeit = millis();
  Serial.print(F("Zustand: "));
  Serial.println(zustandName[neu]);

  switch (neu) {
    case RUHE:
      blinkStoppen();
      break;
    case VORWARNUNG:
      blinkStarten();
      glockeStarten();
      break;
    case SCHLIESSEN:
      blinkStarten();
      glockeStarten();
      schrankenZu();
      break;
    case GESCHLOSSEN:
      glockeStoppen();
      break;
    case OEFFNEN:
      schrankenAuf();
      break;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(sensorLinksPin, INPUT_PULLUP);
  pinMode(sensorRechtsPin, INPUT_PULLUP);
  pinMode(lichtLinksPin, OUTPUT);
  pinMode(lichtRechtsPin, OUTPUT);

  schranke1.attach(schranke1Pin, true);   // true: in Ruhe keine Impulse, das Servo zuckt nicht
  schranke2.attach(schranke2Pin, true);
  schranke1.setSpeedTime(schrankenZeit180);
  schranke2.setSpeedTime(schrankenZeit180);
  schrankenAuf();                         // der erste write() nach attach() stellt sofort
  wechsleZu(RUHE);
}

void loop() {
  bool zugDa = belegt(sensorLinksPin) || belegt(sensorRechtsPin);
  unsigned long imZustand = millis() - zustandSeit;

  if (zustand != RUHE) zugBeobachten();

  switch (zustand) {
    case RUHE:
      if (zugDa) {
        zugKommt();
        wechsleZu(VORWARNUNG);
      }
      break;
    case VORWARNUNG:
      if (imZustand >= vorwarnZeit) wechsleZu(SCHLIESSEN);
      break;
    case SCHLIESSEN:
      if (schrankenStehen()) wechsleZu(GESCHLOSSEN);
      break;
    case GESCHLOSSEN:
      if (zugDurch()) wechsleZu(OEFFNEN);
      else if (!ausfahrtGesehen && !zugDa && millis() - zuletztBelegt >= notOeffnenZeit) {
        Serial.println(F("Kein Zug am Ausfahrsensor, öffne trotzdem"));
        wechsleZu(OEFFNEN);
      }
      break;
    case OEFFNEN:
      if (zugDa) {                        // neuer Zug, während die Schranken hochgehen
        zugKommt();
        wechsleZu(SCHLIESSEN);
      } else if (schrankenStehen()) {
        wechsleZu(RUHE);
      }
      break;
  }

  blinkAktualisieren();
  glockeAktualisieren();
}
