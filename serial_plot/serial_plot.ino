void setup(){
  Serial.begin(115200);
}
void loop(){
  int licht = analogRead(A0);       // Fotowiderstand
  Serial.print("Licht:");
  Serial.println(licht);            // eine Zahl pro Zeile ergibt eine Kurve
  delay(20);
}
