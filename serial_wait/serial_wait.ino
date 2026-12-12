void setup(){
  Serial.begin(9600);
  while (!Serial) {}   // wartet, bis der serielle Monitor verbunden ist
  Serial.println("Los geht's");
}
void loop(){}
