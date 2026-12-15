// Funduino Cube, Stunde 6: Nachtlicht
// Wird es dunkel, geht die gelbe LED (Nr. 1) an.
// Der Lichtsensor (Fotowiderstand, Nr. 9) liefert: hell = hoher Wert, dunkel = niedriger Wert.

const int lichtSensor = A7;   // Fotowiderstand an A7, Werte 0 bis 1023
const int ledGelb     = 11;   // gelbe LED an D11

const int schwelle = 300;     // unter diesem Wert gilt es als dunkel; im Klassenraum ausprobieren

void setup() {
  pinMode(ledGelb, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int licht = analogRead(lichtSensor);
  Serial.println(licht);              // Messwert ansehen, um die Schwelle zu finden

  if (licht < schwelle) {
    digitalWrite(ledGelb, HIGH);      // dunkel: Licht an
  } else {
    digitalWrite(ledGelb, LOW);       // hell: Licht aus
  }
  delay(200);
}
