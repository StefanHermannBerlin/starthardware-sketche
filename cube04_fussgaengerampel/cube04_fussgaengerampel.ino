// Funduino Cube, Stunde 4: Fußgängerampel mit Taster
// Die Autoampel (Nr. 1) steht auf Grün. Drückt jemand den Taster (Nr. 2),
// schaltet sie über Gelb auf Rot. Der Lautsprecher (Nr. 4) tickt,
// solange alle zu Fuß über die Straße dürfen. Danach wird es wieder grün.
// EVA: Eingabe = Taster, Verarbeitung = if-Abfrage, Ausgabe = LEDs und Ton.

const int ledRot       = 12;   // rote LED an D12
const int ledGelb      = 11;   // gelbe LED an D11
const int ledGruen     = 10;   // grüne LED an D10
const int taster       = 9;    // Taster an D9, gedrückt = HIGH
const int lautsprecher = 7;    // Lautsprecher an D7

const int gehZeit = 5;         // so viele Sekunden dauert die Fußgängerphase

void setup() {
  pinMode(ledRot, OUTPUT);
  pinMode(ledGelb, OUTPUT);
  pinMode(ledGruen, OUTPUT);
  pinMode(taster, INPUT);      // der Cube hat einen Widerstand nach GND
  digitalWrite(ledGruen, HIGH);   // Start: Autos haben Grün
}

void loop() {
  if (digitalRead(taster) == HIGH) {   // Eingabe: Taster gedrückt?
    // Grün -> Gelb
    digitalWrite(ledGruen, LOW);
    digitalWrite(ledGelb, HIGH);
    delay(2000);

    // Gelb -> Rot
    digitalWrite(ledGelb, LOW);
    digitalWrite(ledRot, HIGH);
    delay(1000);

    // Fußgängerphase: jede Sekunde ein Tick
    for (int s = 0; s < gehZeit; s++) {
      tone(lautsprecher, 1000, 50);
      delay(1000);
    }

    // Rot -> Rot-Gelb -> Grün
    digitalWrite(ledGelb, HIGH);
    delay(1000);
    digitalWrite(ledRot, LOW);
    digitalWrite(ledGelb, LOW);
    digitalWrite(ledGruen, HIGH);
  }
}
