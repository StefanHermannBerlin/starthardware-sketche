// DFPlayer Mini: Prüf-Sketch für die Fehlersuche
// starthardware.org, Stand Dezember 2026
//
// Bibliothek: DFRobotDFPlayerMini von DFRobot, Version 1.0.6
// (Bibliotheksverwalter, Suche „DFRobotDFPlayerMini“).
// Übersetzt für Uno, Nano, Mega, Leonardo, Nano Every und ESP32-DevKit (WROOM).
// Nachbauten verhalten sich verschieden. An einem echten DFPlayer
// ist dieser Sketch noch nicht gelaufen.
//
// Anschluss am Uno oder Nano:
//   DFPlayer VCC   -> 5V
//   DFPlayer GND   -> GND
//   DFPlayer TX    -> Pin 10
//   DFPlayer RX    -> 1-kOhm-Widerstand -> Pin 11
//   DFPlayer SPK1  -> Lautsprecher (8 Ohm, mindestens 4 Ohm, 1 bis 3 W)
//   DFPlayer SPK2  -> Lautsprecher (SPK1 und SPK2 nie an GND)
//   DFPlayer BUSY  -> Pin 4 (optional)
//
// Seriellen Monitor auf 115200 Baud und "Neue Zeile" stellen.

#include <DFRobotDFPlayerMini.h>

// ---------- Einstellungen ----------
const bool mitQuittung = false;    // true nur zum Vergleich: manche Nachbauten hängen damit
const int startLautstaerke = 15;   // 0 bis 30; zum Testen nicht zu laut
const int busyPin = 4;             // BUSY des DFPlayers (LOW = spielt), -1 = nicht angeschlossen

// ---------- Serielle Schnittstelle zum DFPlayer ----------
#if defined(ESP32)
// ESP32-DevKit: zweite Hardware-Schnittstelle. DFPlayer aus 3V3 versorgen.
const int rxPin = 16;              // an TX des DFPlayers
const int txPin = 17;              // an RX des DFPlayers
HardwareSerial dfSerial(2);
const char anschluss[] = "Serial2, RX = GPIO 16, TX = GPIO 17";
#elif defined(HAVE_HWSERIAL1) || defined(ARDUINO_AVR_NANO_EVERY)
// Mega, Nano Every, Leonardo: eigene Hardware-Schnittstelle Serial1
#define dfSerial Serial1
const char anschluss[] = "Serial1 (Pins RX1 und TX1)";
#else
// Uno und Nano: SoftwareSerial auf zwei freien Pins
#include <SoftwareSerial.h>
const int rxPin = 10;              // an TX des DFPlayers
const int txPin = 11;              // über 1 kOhm an RX des DFPlayers
SoftwareSerial dfSerial(rxPin, txPin);
const char anschluss[] = "SoftwareSerial, RX = Pin 10, TX = Pin 11";
#endif

// Abfragen an den DFPlayer (Befehlsnummern aus dem Datenblatt)
const uint8_t FRAGE_ZUSTAND = 0x42;
const uint8_t FRAGE_LAUTSTAERKE = 0x43;
const uint8_t FRAGE_DATEIEN = 0x48;
const uint8_t FRAGE_AKTUELLE_DATEI = 0x4C;
const uint8_t FRAGE_ORDNER = 0x4F;

DFRobotDFPlayerMini player;

int lautstaerke = startLautstaerke;
char eingabe[12];                  // Befehl aus dem seriellen Monitor
byte eingabeLaenge = 0;
unsigned long letztesZeichen = 0;

// ---------- Hilfsfunktionen ----------

// Übersetzt die Fehlernummern des DFPlayers.
void zeigeFehler(int code) {
  Serial.print(F("DFPlayer meldet Fehler "));
  Serial.print(code);
  Serial.print(F(": "));
  switch (code) {
    case Busy:             Serial.println(F("beschäftigt oder keine Karte (im Beispiel der Bibliothek: \"Card not found\")")); break;
    case Sleeping:         Serial.println(F("schläft (Sleeping)")); break;
    case SerialWrongStack: Serial.println(F("Befehl kam verstümmelt an (Get Wrong Stack)")); break;
    case CheckSumNotMatch: Serial.println(F("Prüfsumme falsch (Check Sum Not Match)")); break;
    case FileIndexOut:     Serial.println(F("diese Nummer gibt es nicht (File Index Out of Bound)")); break;
    case FileMismatch:     Serial.println(F("Datei nicht gefunden (Cannot Find File)")); break;
    case Advertise:        Serial.println(F("spielt gerade eine Einblendung (In Advertise)")); break;
    case 8:                Serial.println(F("Karte nicht lesbar (laut Datenblatt)")); break;
    default:               Serial.println(F("unbekannt")); break;
  }
}

// Zeigt, was der DFPlayer von sich aus meldet.
void zeigeMeldung(uint8_t typ, int wert) {
  switch (typ) {
    case TimeOut:              Serial.println(F("Keine Antwort vom DFPlayer (Time Out!)")); break;
    case WrongStack:           Serial.println(F("Unlesbare Antwort vom DFPlayer (Stack Wrong!)")); break;
    case DFPlayerCardInserted: Serial.println(F("Karte eingesteckt")); break;
    case DFPlayerCardRemoved:  Serial.println(F("Karte entfernt")); break;
    case DFPlayerCardOnline:   Serial.println(F("Karte bereit")); break;
    case DFPlayerPlayFinished:
      Serial.print(F("Datei "));
      Serial.print(wert);
      Serial.println(F(" zu Ende gespielt"));
      break;
    case DFPlayerError:        zeigeFehler(wert); break;
    default: break;
  }
}

// Holt liegengebliebene Meldungen ab, damit die nächste Antwort
// wirklich zur nächsten Frage gehört.
void raeumeAuf() {
  unsigned long start = millis();
  while (millis() - start < 50) {
    if (player.available()) zeigeMeldung(player.readType(), player.read());
  }
}

// Stellt eine Frage an den DFPlayer und prüft, ob die Antwort dazu passt.
// Ergebnis: die Zahl aus der Antwort oder -1 = keine passende Antwort.
int frage(uint8_t was) {
  for (byte versuch = 0; versuch < 2; versuch++) {
    raeumeAuf();
    int wert = -1;
    switch (was) {
      case FRAGE_ZUSTAND:        wert = player.readState(); break;
      case FRAGE_LAUTSTAERKE:    wert = player.readVolume(); break;
      case FRAGE_DATEIEN:        wert = player.readFileCounts(); break;
      case FRAGE_AKTUELLE_DATEI: wert = player.readCurrentFileNumber(); break;
      case FRAGE_ORDNER:         wert = player.readFolderCounts(); break;
    }
    if (wert >= 0 && player.readType() == DFPlayerFeedBack && player.readCommand() == was) return wert;
    if (player.readType() == DFPlayerError) return -1;   // Fehlermeldung: nicht noch einmal fragen
  }
  return -1;
}

// Gibt eine Antwort aus; -1 heißt "keine Antwort".
void zeigeWert(const __FlashStringHelper* name, int wert) {
  Serial.print(name);
  if (wert < 0) Serial.print(F("keine Antwort"));
  else Serial.print(wert);
}

void zeigeInfo() {
  // erst alle Werte holen, dann ausgeben: so stehen Meldungen nicht mitten in der Zeile
  int zustand = frage(FRAGE_ZUSTAND);
  int lautst = frage(FRAGE_LAUTSTAERKE);
  int dateien = frage(FRAGE_DATEIEN);
  int ordner = frage(FRAGE_ORDNER);
  int aktuell = frage(FRAGE_AKTUELLE_DATEI);
  zeigeWert(F("Zustand: "), zustand);
  zeigeWert(F("  Lautstärke: "), lautst);
  zeigeWert(F("  Dateien: "), dateien);
  zeigeWert(F("  Ordner: "), ordner);
  zeigeWert(F("  aktuelle Datei: "), aktuell);
  Serial.println();
  if (busyPin >= 0) {
    Serial.print(F("BUSY: "));
    Serial.println(digitalRead(busyPin) == LOW ? F("LOW, spielt") : F("HIGH, spielt nicht"));
  }
}

void zeigeHilfe() {
  Serial.println(F("Befehle (eingeben, dann Enter):"));
  Serial.println(F("  5      fünfte Datei auf der Karte, in der Reihenfolge des Kopierens"));
  Serial.println(F("  m5     Datei /mp3/0005.mp3"));
  Serial.println(F("  o1 5   Datei /01/005.mp3 (Ordner 1 bis 99, Datei 1 bis 255)"));
  Serial.println(F("  + / -  lauter / leiser"));
  Serial.println(F("  p      Pause,  w  weiter"));
  Serial.println(F("  i      Zustand, Lautstärke, Dateien, Ordner, aktuelle Datei"));
}

// Liest bis zu zwei Zahlen aus der Eingabe, z. B. "o1 5".
// Zahlen über 9999 werden zu 10000, damit nichts überläuft.
byte leseZahlen(const char* text, int* a, int* b) {
  byte anzahl = 0;
  int wert = -1;
  for (const char* c = text; ; c++) {
    if (*c >= '0' && *c <= '9') {
      if (wert < 0) wert = 0;
      if (wert < 1000) wert = wert * 10 + (*c - '0');
      else wert = 10000;
    } else {
      if (wert >= 0) {
        if (anzahl == 0) *a = wert; else *b = wert;
        anzahl++;
        wert = -1;
        if (anzahl == 2) break;
      }
      if (*c == '\0') break;
    }
  }
  return anzahl;
}

void fuehreAus(const char* befehl) {
  int a = 0, b = 0;
  byte zahlen = leseZahlen(befehl, &a, &b);
  char art = befehl[0];

  if (art == '+' || art == '-') {
    lautstaerke = constrain(lautstaerke + (art == '+' ? 3 : -3), 0, 30);
    player.volume(lautstaerke);
    Serial.print(F("Lautstärke "));
    Serial.println(lautstaerke);
  } else if (art == 'p') {
    player.pause();
    Serial.println(F("Pause"));
  } else if (art == 'w') {
    player.start();
    Serial.println(F("weiter"));
  } else if (art == 'i') {
    zeigeInfo();
  } else if (art == 'm' && zahlen == 1 && a >= 1 && a <= 9999) {
    Serial.print(F("spiele /mp3/"));
    if (a < 1000) Serial.print('0');
    if (a < 100) Serial.print('0');
    if (a < 10) Serial.print('0');
    Serial.print(a);
    Serial.println(F(".mp3"));
    player.playMp3Folder(a);
  } else if (art == 'o' && zahlen == 2 && a >= 1 && a <= 99 && b >= 1 && b <= 255) {
    Serial.print(F("spiele Ordner "));
    Serial.print(a);
    Serial.print(F(", Datei "));
    Serial.println(b);
    player.playFolder(a, b);
  } else if (art >= '0' && art <= '9' && zahlen == 1 && a >= 1 && a <= 9999) {
    Serial.print(F("spiele Datei Nummer "));
    Serial.println(a);
    player.play(a);
  } else {
    zeigeHilfe();
  }
}

// ---------- Programm ----------

void setup() {
  Serial.begin(115200);
  // Leonardo: bis 4 s auf den seriellen Monitor warten, sonst geht die Ausgabe verloren
  while (!Serial && millis() < 4000) {}
  // Pull-up: Ohne Kabel an BUSY liest der Pin HIGH statt Zufallswerte.
  if (busyPin >= 0) pinMode(busyPin, INPUT_PULLUP);

#if defined(ESP32)
  dfSerial.begin(9600, SERIAL_8N1, rxPin, txPin);
#else
  dfSerial.begin(9600);
#endif

  Serial.println();
  Serial.println(F("DFPlayer-Prüfung"));
  Serial.print(F("Anschluss: "));
  Serial.println(anschluss);
  Serial.println(F("Warte auf den DFPlayer, das dauert ein paar Sekunden ..."));
  delay(1000);                     // der DFPlayer braucht nach dem Einschalten etwas Zeit

  // Prüfung 1: Neustart des DFPlayers, bis 2 s auf "Karte bereit" warten
  player.begin(dfSerial, mitQuittung, true);
  uint8_t nachStart = player.readType();
  Serial.print(F("1. Start: "));
  if (nachStart == DFPlayerCardOnline) {
    Serial.println(F("DFPlayer meldet \"Karte bereit\"."));
  } else if (nachStart == DFPlayerError) {
    zeigeFehler(player.read());
  } else {
    Serial.println(F("keine Meldung \"Karte bereit\". Prüfung 2 zeigt, ob er antwortet."));
  }

  // Prüfung 2: Antwortet der DFPlayer überhaupt?
  int zustand = frage(FRAGE_ZUSTAND);
  uint8_t antwortTyp = player.readType();
  Serial.print(F("2. Verbindung: "));
  if (zustand >= 0) {
    Serial.println(F("DFPlayer antwortet."));
  } else if (antwortTyp == DFPlayerError) {
    Serial.print(F("DFPlayer antwortet mit einer Fehlermeldung. "));
    zeigeFehler(player.read());
  } else if (antwortTyp == WrongStack) {
    Serial.println(F("Antwort unlesbar. Wackelkontakt, Störung oder falsche Pins."));
  } else {
    Serial.println(F("keine Antwort."));
    Serial.println(F("   Prüfe: TX und RX über Kreuz? Pins wie oben? 5 V und GND? Pins gut gesteckt?"));
  }

  // Prüfung 3: Findet er Dateien auf der Karte?
  int dateien = frage(FRAGE_DATEIEN);
  Serial.print(F("3. Karte: "));
  if (dateien > 0) {
    Serial.print(dateien);
    Serial.println(F(" Dateien gefunden (versteckte Dateien zählen mit)."));
  } else if (dateien == 0) {
    Serial.println(F("keine Dateien gefunden. Karte, Format (FAT32) oder Kontakt prüfen."));
  } else {
    Serial.println(F("keine Antwort, siehe Prüfung 2."));
  }

  // Prüfung 4: erste Datei spielen
  player.volume(lautstaerke);
  player.play(1);
  Serial.println(F("4. Spiele die erste Datei auf der Karte ..."));
  delay(400);                      // kurz warten, bis BUSY umschaltet
  if (busyPin >= 0) {
    if (digitalRead(busyPin) == LOW) {
      Serial.println(F("   BUSY ist LOW: Der DFPlayer spielt. Hörst du nichts, prüfe den Lautsprecher."));
    } else {
      Serial.println(F("   BUSY ist HIGH: Der DFPlayer spielt nicht (oder BUSY ist nicht angeschlossen)."));
    }
  }

  Serial.println();
  zeigeHilfe();
}

void loop() {
  // Meldungen des DFPlayers anzeigen
  if (player.available()) {
    zeigeMeldung(player.readType(), player.read());
  }

  // Befehle aus dem seriellen Monitor sammeln.
  // Ein Befehl ist fertig bei Zeilenende oder nach 300 ms Pause.
  while (Serial.available()) {
    char c = Serial.read();
    letztesZeichen = millis();
    if (c == '\n' || c == '\r') {
      if (eingabeLaenge > 0) {     // sofort ausführen, dann nächste Zeile
        eingabe[eingabeLaenge] = '\0';
        fuehreAus(eingabe);
        eingabeLaenge = 0;
      }
    } else if (eingabeLaenge < sizeof(eingabe) - 1) {
      eingabe[eingabeLaenge++] = c;
    }
  }
  if (eingabeLaenge > 0 && millis() - letztesZeichen > 300) {
    eingabe[eingabeLaenge] = '\0';
    fuehreAus(eingabe);
    eingabeLaenge = 0;
  }
}
