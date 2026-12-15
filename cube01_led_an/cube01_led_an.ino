// Funduino Cube, Stunde 1: Das erste Programm
// Die rote LED (Nr. 1 auf dem Cube) geht an und bleibt an.

const int ledRot = 12;   // rote LED, auf dem Cube fest an Pin D12

void setup() {
  pinMode(ledRot, OUTPUT);      // Pin 12 ist ein Ausgang
  digitalWrite(ledRot, HIGH);   // LED an
}

void loop() {
  // bleibt leer: Die LED soll nur einmal eingeschaltet werden
}
