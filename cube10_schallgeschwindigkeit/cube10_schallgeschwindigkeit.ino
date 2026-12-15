// Funduino Cube, Stunde 10, Physik: Schallgeschwindigkeit messen
// Stelle ein Buch in bekanntem Abstand vor den Ultraschallsensor (Nr. 5).
// Der Sketch misst die Laufzeit und rechnet daraus die Schallgeschwindigkeit aus.

const int trigger = 6;   // Ultraschall Trigger an D6
const int echo    = 5;   // Ultraschall Echo an D5

const float abstandCm = 30.0;   // hier den gemessenen Abstand zum Buch eintragen

void setup() {
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);
  Serial.begin(9600);
  Serial.println("Laufzeit (us), Schallgeschwindigkeit (m/s)");
}

void loop() {
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  long dauer = pulseIn(echo, HIGH, 30000);   // hin und zurück, in Mikrosekunden

  if (dauer > 0) {
    // Weg = 2 x Abstand. v = Weg / Zeit. cm/µs mal 10000 = m/s
    float v = (2.0 * abstandCm / dauer) * 10000.0;
    Serial.print(dauer);
    Serial.print(", ");
    Serial.println(v, 0);
  }
  delay(500);
}
