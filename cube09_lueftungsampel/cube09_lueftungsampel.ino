// Funduino Cube, Stunde 9: Wetterstation und Lüftungsampel
// Der DHT11 (Nr. 13) misst Temperatur und Luftfeuchte. Das Display (Nr. 11)
// zeigt beide Werte, die LEDs (Nr. 1) zeigen die Luftfeuchte als Ampel.
// Bibliotheken: "DHT sensor library" (Adafruit) mit "Adafruit Unified Sensor",
// "SSD1306Ascii" (Bill Greiman).

#include <Wire.h>
#include "SSD1306Ascii.h"
#include "SSD1306AsciiWire.h"
#include <DHT.h>

const int dhtPin   = A3;   // DHT11 an A3
const int ledRot   = 12;
const int ledGelb  = 11;
const int ledGruen = 10;

const int feuchteGelb = 50;   // ab 50 % gelb
const int feuchteRot  = 60;   // ab 60 % rot: lüften

DHT dht(dhtPin, DHT11);
SSD1306AsciiWire oled;

void setup() {
  pinMode(ledRot, OUTPUT);
  pinMode(ledGelb, OUTPUT);
  pinMode(ledGruen, OUTPUT);
  Serial.begin(9600);
  dht.begin();
  Wire.begin();
  oled.begin(&Adafruit128x64, 0x3C);
  oled.setFont(Adafruit5x7);
  oled.clear();
}

void loop() {
  float temperatur = dht.readTemperature();   // Grad Celsius
  float feuchte    = dht.readHumidity();      // Prozent relative Luftfeuchte

  if (isnan(temperatur) || isnan(feuchte)) {  // isnan = "keine Zahl": Messung fehlgeschlagen
    oled.setCursor(0, 0);
    oled.println("Sensorfehler");
    delay(2000);
    return;
  }

  // Ausgabe auf dem Display
  oled.setCursor(0, 0);
  oled.set2X();
  oled.print(temperatur, 1);
  oled.println(" C  ");
  oled.print(feuchte, 0);
  oled.println(" %  ");
  oled.set1X();

  // Ausgabe für den seriellen Monitor oder Plotter: Temperatur, Feuchte
  Serial.print(temperatur, 1);
  Serial.print(",");
  Serial.println(feuchte, 0);

  // Lüftungsampel
  digitalWrite(ledGruen, feuchte < feuchteGelb);
  digitalWrite(ledGelb,  feuchte >= feuchteGelb && feuchte < feuchteRot);
  digitalWrite(ledRot,   feuchte >= feuchteRot);

  delay(2000);   // der DHT11 schafft höchstens eine Messung pro Sekunde
}
