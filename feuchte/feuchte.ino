const int sensorPin = A0;
const int wertTrocken = 520;   // dein Messwert an der Luft
const int wertNass = 260;      // dein Messwert in einem Glas Wasser

void setup() {
  Serial.begin(9600);
}

void loop() {
  int roh = analogRead(sensorPin);
  int prozent = map(roh, wertTrocken, wertNass, 0, 100);
  prozent = constrain(prozent, 0, 100);   // nicht unter 0 % oder über 100 %

  Serial.print("Rohwert: ");
  Serial.print(roh);
  Serial.print("   Feuchte: ");
  Serial.print(prozent);
  Serial.println(" %");
  delay(1000);
}
