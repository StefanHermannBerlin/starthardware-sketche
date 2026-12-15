// Funduino Cube, Stunde 12: Farben mischen mit dem LED-Ring
// Der Ring (Nr. 6) hat 12 RGB-LEDs vom Typ WS2812B. Jede LED mischt ihre Farbe
// aus Rot, Grün und Blau (je 0 bis 255). Das Potentiometer (Nr. 10) dreht
// einen Lichtpunkt im Kreis, der Taster (Nr. 2) wechselt die Farbe.
// Bibliothek: Adafruit NeoPixel (Adafruit).

#include <Adafruit_NeoPixel.h>

const int ringPin   = 4;    // Datenleitung des LED-Rings an D4
const int anzahlLed = 12;
const int poti      = A6;
const int taster    = 9;

const int helligkeit = 40;  // 0 bis 255. Niedrig lassen: 12 LEDs voll weiß ziehen über 0,7 A

Adafruit_NeoPixel ring(anzahlLed, ringPin, NEO_GRB + NEO_KHZ800);

// drei Grundfarben und drei Mischfarben: {Rot, Grün, Blau}
const byte farben[6][3] = {
  {255,   0,   0},   // Rot
  {  0, 255,   0},   // Grün
  {  0,   0, 255},   // Blau
  {255, 255,   0},   // Gelb = Rot + Grün
  {  0, 255, 255},   // Cyan = Grün + Blau
  {255,   0, 255},   // Magenta = Rot + Blau
};
int farbNummer = 0;

void setup() {
  pinMode(taster, INPUT);
  ring.begin();
  ring.setBrightness(helligkeit);
  ring.show();   // alle LEDs aus
}

void loop() {
  if (digitalRead(taster) == HIGH) {
    farbNummer = (farbNummer + 1) % 6;   // nächste Farbe, nach der letzten wieder die erste
    while (digitalRead(taster) == HIGH) {
      delay(10);
    }
  }

  int position = map(analogRead(poti), 0, 1024, 0, anzahlLed);   // 0 bis 11

  ring.clear();
  ring.setPixelColor(position, ring.Color(farben[farbNummer][0],
                                          farben[farbNummer][1],
                                          farben[farbNummer][2]));
  ring.show();
  delay(20);
}
