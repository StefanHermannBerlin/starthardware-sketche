// Funduino Cube, Stunde 7: Alarmanlage
// Ein Zustandsautomat mit drei Zuständen:
//   0 AUS     grüne LED an. Taster -> SCHARF
//   1 SCHARF  gelbe LED an. Bewegung -> ALARM, Taster -> AUS
//   2 ALARM   rote LED blinkt, Sirene. Taster -> AUS

const int ledRot       = 12;   // rote LED an D12
const int ledGelb      = 11;   // gelbe LED an D11
const int ledGruen     = 10;   // grüne LED an D10
const int taster       = 9;    // Taster an D9, gedrückt = HIGH
const int bewegung     = 8;    // Bewegungsmelder (PIR, Nr. 3) an D8, Bewegung = HIGH
const int lautsprecher = 7;    // Lautsprecher an D7

const int AUS    = 0;
const int SCHARF = 1;
const int ALARM  = 2;

int zustand = AUS;

void setup() {
  pinMode(ledRot, OUTPUT);
  pinMode(ledGelb, OUTPUT);
  pinMode(ledGruen, OUTPUT);
  pinMode(taster, INPUT);
  pinMode(bewegung, INPUT);
}

// wartet, bis der Taster losgelassen ist, damit ein Druck nur einmal zählt
void warteAufLoslassen() {
  while (digitalRead(taster) == HIGH) {
    delay(10);
  }
  delay(50);
}

void loop() {
  bool gedrueckt = digitalRead(taster) == HIGH;

  if (zustand == AUS) {
    digitalWrite(ledGruen, HIGH);
    digitalWrite(ledGelb, LOW);
    digitalWrite(ledRot, LOW);
    if (gedrueckt) {
      warteAufLoslassen();
      zustand = SCHARF;
    }
  } else if (zustand == SCHARF) {
    digitalWrite(ledGruen, LOW);
    digitalWrite(ledGelb, HIGH);
    if (digitalRead(bewegung) == HIGH) {
      zustand = ALARM;
    }
    if (gedrueckt) {
      warteAufLoslassen();
      zustand = AUS;
    }
  } else if (zustand == ALARM) {
    digitalWrite(ledGelb, LOW);
    digitalWrite(ledRot, HIGH);
    tone(lautsprecher, 880, 150);
    delay(200);
    digitalWrite(ledRot, LOW);
    tone(lautsprecher, 660, 150);
    delay(200);
    if (digitalRead(taster) == HIGH) {
      warteAufLoslassen();
      zustand = AUS;
    }
  }
}
