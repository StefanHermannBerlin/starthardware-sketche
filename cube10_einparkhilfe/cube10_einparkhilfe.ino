// Funduino Cube, Stunde 10: Einparkhilfe
// Der Ultraschallsensor (Nr. 5) misst den Abstand. Je näher ein Gegenstand,
// desto schneller piept der Lautsprecher (Nr. 4). Die LEDs (Nr. 1) zeigen die Zone.

const int trigger      = 6;    // Ultraschall Trigger an D6
const int echo         = 5;    // Ultraschall Echo an D5
const int lautsprecher = 7;
const int ledRot       = 12;
const int ledGelb      = 11;
const int ledGruen     = 10;

const int nah  = 10;   // unter 10 cm: Dauerton, rot
const int fern = 40;   // über 40 cm: kein Ton, grün

void setup() {
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(ledRot, OUTPUT);
  pinMode(ledGelb, OUTPUT);
  pinMode(ledGruen, OUTPUT);
  Serial.begin(9600);
}

// misst den Abstand in Zentimetern, 0 = kein Echo
int messeAbstand() {
  digitalWrite(trigger, LOW);
  delayMicroseconds(2);
  digitalWrite(trigger, HIGH);           // 10 µs Impuls startet die Messung
  delayMicroseconds(10);
  digitalWrite(trigger, LOW);
  long dauer = pulseIn(echo, HIGH, 30000);   // Laufzeit hin und zurück in µs
  return dauer * 0.0343 / 2;             // Schall: 343 m/s = 0,0343 cm/µs
}

void loop() {
  int abstand = messeAbstand();
  Serial.println(abstand);

  if (abstand == 0 || abstand > fern) {        // frei
    digitalWrite(ledGruen, HIGH);
    digitalWrite(ledGelb, LOW);
    digitalWrite(ledRot, LOW);
    noTone(lautsprecher);
    delay(100);
  } else if (abstand < nah) {                  // zu nah
    digitalWrite(ledGruen, LOW);
    digitalWrite(ledGelb, LOW);
    digitalWrite(ledRot, HIGH);
    tone(lautsprecher, 1000);                  // Dauerton
    delay(100);
  } else {                                     // dazwischen: piepen
    digitalWrite(ledGruen, LOW);
    digitalWrite(ledGelb, HIGH);
    digitalWrite(ledRot, LOW);
    tone(lautsprecher, 1000, 60);
    delay(abstand * 10);                       // 10 cm = 100 ms Pause, 40 cm = 400 ms
  }
}
