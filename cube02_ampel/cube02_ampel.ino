// Funduino Cube, Stunde 2: Ampel
// Die drei LEDs (Nr. 1) schalten wie eine Verkehrsampel:
// rot, rot-gelb, grün, gelb, wieder rot.

const int ledRot   = 12;   // rote LED an D12
const int ledGelb  = 11;   // gelbe LED an D11
const int ledGruen = 10;   // grüne LED an D10

void setup() {
  pinMode(ledRot, OUTPUT);
  pinMode(ledGelb, OUTPUT);
  pinMode(ledGruen, OUTPUT);
}

void loop() {
  // Phase 1: rot
  digitalWrite(ledRot, HIGH);
  digitalWrite(ledGelb, LOW);
  digitalWrite(ledGruen, LOW);
  delay(3000);

  // Phase 2: rot und gelb
  digitalWrite(ledGelb, HIGH);
  delay(1000);

  // Phase 3: grün
  digitalWrite(ledRot, LOW);
  digitalWrite(ledGelb, LOW);
  digitalWrite(ledGruen, HIGH);
  delay(3000);

  // Phase 4: gelb
  digitalWrite(ledGruen, LOW);
  digitalWrite(ledGelb, HIGH);
  delay(1000);
}
