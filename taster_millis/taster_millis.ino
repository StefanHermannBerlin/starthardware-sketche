const int ledPin = 13;
const int buttonPin = 8;
const unsigned long prellzeit = 30;   // Millisekunden

int stabilerZustand = HIGH;           // offen
int letzterMesswert = HIGH;
unsigned long letzteAenderung = 0;
bool ledAn = false;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
}

void loop() {
  int messwert = digitalRead(buttonPin);
  if (messwert != letzterMesswert) {          // Kontakt hat sich bewegt
    letzteAenderung = millis();
    letzterMesswert = messwert;
  }
  if (millis() - letzteAenderung > prellzeit && messwert != stabilerZustand) {
    stabilerZustand = messwert;               // Zustand ist jetzt sicher
    if (stabilerZustand == LOW) {             // gedrückt: LED umschalten
      ledAn = !ledAn;
      digitalWrite(ledPin, ledAn ? HIGH : LOW);
    }
  }
}
