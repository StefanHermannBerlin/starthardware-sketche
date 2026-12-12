void setup() {
  Serial.begin(9600);               // Start der seriellen Kommunikation
}

void loop() {
  int sensorWert = analogRead(A0);  // Auslesen des aktuellen Sensorwertes
  Serial.println(sensorWert);       // Ausgabe des Wertes
  delay(500);                       // zwei Messungen pro Sekunde reichen
}
