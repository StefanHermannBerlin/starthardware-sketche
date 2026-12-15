// Funduino Cube, Stunde 3: Töne und Melodien
// Der Lautsprecher (Nr. 4) spielt eine Tonleiter von c' bis c''.
// Die Tonhöhen stehen in einer Liste (Array).

const int lautsprecher = 7;   // Lautsprecher an D7

// Frequenzen in Hertz: c' d' e' f' g' a' h' c''
const int toene[] = {262, 294, 330, 349, 392, 440, 494, 523};
const int anzahlToene = 8;

const int tonDauer = 300;     // so lange klingt jeder Ton (ms)
const int pause    = 50;      // Stille zwischen zwei Tönen (ms)

void setup() {
  for (int i = 0; i < anzahlToene; i++) {
    tone(lautsprecher, toene[i], tonDauer);
    delay(tonDauer + pause);
  }
}

void loop() {
  // Die Tonleiter läuft nur einmal. Neu starten: Reset-Taste am Nano.
}
