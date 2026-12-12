void setup(){
  Serial.begin(115200);      // startet serielle Kommunikation mit einer Baud-Rate von 115200
}

void loop(){
  int sensorWert = analogRead(0);  // liest einen Fotowiderstand aus
  for (int i=0; i<(sensorWert/10); i++){
    Serial.print("*");
  }
  Serial.println("");  // sendet einen Zeilenumbruch
  delay(10);               // kurze Pause
}
