void setup(){
  Serial.begin(9600);      // startet serielle Kommunikation mit einer Baud-Rate von 9600
}

void loop(){
  Serial.print(millis());  // sendet aktuelle Millisekunden
  Serial.print(" ");       // sendet ein Leerzeichen
  delay(10);               // kurze Pause
}
