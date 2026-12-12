const int ledPin = 13;      // LED über 220 Ohm an Pin 13
const int tasterPin = 2;    // Taster zwischen Pin 2 und GND

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(tasterPin, INPUT_PULLUP);   // interner Pull-up-Widerstand
}

void loop() {
  if (digitalRead(tasterPin) == LOW) {   // gedrückt
    digitalWrite(ledPin, HIGH);          // LED an
  } else {
    digitalWrite(ledPin, LOW);           // LED aus
  }
}
