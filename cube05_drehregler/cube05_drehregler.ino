// Funduino Cube, Stunde 5: Drehregler
// Das Potentiometer (Nr. 10) bestimmt, wie schnell die gelbe LED (Nr. 1) blinkt.
// Der Messwert erscheint im seriellen Monitor (9600 Baud).

const int poti    = A6;   // Potentiometer an A6, Werte 0 bis 1023
const int ledGelb = 11;   // gelbe LED an D11

void setup() {
  pinMode(ledGelb, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int wert = analogRead(poti);   // Eingabe: 0 (links) bis 1023 (rechts)
  Serial.println(wert);

  int pause = wert + 50;         // Verarbeitung: mindestens 50 ms Pause

  digitalWrite(ledGelb, HIGH);   // Ausgabe: einmal blinken
  delay(pause);
  digitalWrite(ledGelb, LOW);
  delay(pause);
}
