const int ledPin = 13;
const int buttonPin = 8;

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);   // interner Pull-up: offen = HIGH, gedrückt = LOW
}

void loop() {
  if (digitalRead(buttonPin) == LOW) {   // Taster gedrückt
    digitalWrite(ledPin, HIGH);
  } else {
    digitalWrite(ledPin, LOW);
  }
}
