// Funduino Cube, Stunde 5, Aufgabe für Fortgeschrittene: Dimmer
// Das Potentiometer (Nr. 10) regelt die Helligkeit der grünen LED (Nr. 1).
// D10 kann PWM (schnelles An und Aus), D12 nicht.

const int poti     = A6;   // Potentiometer an A6, Werte 0 bis 1023
const int ledGruen = 10;   // grüne LED an D10 (PWM-fähig)

void setup() {
  pinMode(ledGruen, OUTPUT);
}

void loop() {
  int wert = analogRead(poti);                     // 0 bis 1023
  int helligkeit = map(wert, 0, 1023, 0, 255);     // umrechnen auf 0 bis 255
  analogWrite(ledGruen, helligkeit);
  delay(10);
}
