// Funduino Cube, Stunde 11: Zeigerinstrument mit Servo
// Das Potentiometer (Nr. 10) stellt den Winkel des Servos (Nr. 7) ein.
// map() rechnet 0 bis 1023 in 0 bis 180 Grad um.
// Bibliothek: Servo (Arduino), in der Arduino IDE schon enthalten.

#include <Servo.h>

const int poti     = A6;   // Potentiometer an A6
const int servoPin = 3;    // Servo-Anschluss an D3

Servo zeiger;

void setup() {
  zeiger.attach(servoPin);
}

void loop() {
  int wert = analogRead(poti);                // 0 bis 1023
  int winkel = map(wert, 0, 1023, 0, 180);    // 0 bis 180 Grad
  zeiger.write(winkel);
  delay(20);
}
