#include <Bounce2.h>

const int ledPin = 13;
const int buttonPin = 8;

Bounce myButton = Bounce();

void setup() {
  pinMode(ledPin, OUTPUT);
  myButton.attach(buttonPin, INPUT_PULLUP);
  myButton.interval(5);   // 5 ms zum Entprellen
}

void loop() {
  myButton.update();
  if (myButton.fell()) {   // Taster wurde gerade gedrückt
    digitalWrite(ledPin, HIGH);
  }
  if (myButton.rose()) {   // Taster wurde gerade losgelassen
    digitalWrite(ledPin, LOW);
  }
}
