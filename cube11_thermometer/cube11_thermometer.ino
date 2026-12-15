// Funduino Cube, Stunde 11, Aufgabe: Thermometer mit Zeiger
// Der Servo (Nr. 7) zeigt die Temperatur des DHT11 (Nr. 13) an:
// 10 °C = 0 Grad, 35 °C = 180 Grad.
// Bibliotheken: Servo (Arduino), "DHT sensor library" (Adafruit) mit "Adafruit Unified Sensor".

#include <Servo.h>
#include <DHT.h>

const int dhtPin   = A3;   // DHT11 an A3
const int servoPin = 3;    // Servo an D3

const int tempMin = 10;    // Skala links
const int tempMax = 35;    // Skala rechts

DHT dht(dhtPin, DHT11);
Servo zeiger;

void setup() {
  dht.begin();
  zeiger.attach(servoPin);
}

void loop() {
  float temperatur = dht.readTemperature();
  if (!isnan(temperatur)) {
    int t = constrain((int)temperatur, tempMin, tempMax);   // Werte außerhalb der Skala abschneiden
    int winkel = map(t, tempMin, tempMax, 0, 180);
    zeiger.write(winkel);
  }
  delay(2000);
}
