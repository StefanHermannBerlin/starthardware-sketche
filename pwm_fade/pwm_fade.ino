const int ledPin = 9;   // PWM-Pin (auf dem Uno mit ~ markiert)

void setup() {
  pinMode(ledPin, OUTPUT);
}

void loop() {
  for (int wert = 0; wert <= 255; wert++) {   // heller werden
    analogWrite(ledPin, wert);
    delay(5);
  }
  for (int wert = 255; wert >= 0; wert--) {   // dunkler werden
    analogWrite(ledPin, wert);
    delay(5);
  }
}
