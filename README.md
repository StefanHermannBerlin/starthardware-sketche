# Arduino-Sketche von starthardware.org

Hier liegen die Sketche aus den Artikeln auf [starthardware.org](https://starthardware.org).
Jeder Sketch wird bei jeder Änderung automatisch übersetzt, für die Boards in seiner Datei `pruefen.txt`.
Das Häkchen bei den Commits zeigt, ob alles durchläuft.

Übersetzt heißt nicht getestet. Was am echten Aufbau geprüft ist, steht im jeweiligen Artikel.

## Die Sketche

| Ordner | Artikel | Boards | Bibliothek |
|---|---|---|---|
| `dfplayer-fehlersuche` | DFPlayer Mini funktioniert nicht? (in Arbeit) | Uno, Nano, Mega, Nano Every, ESP32 | DFRobotDFPlayerMini 1.0.6 (DFRobot) |
| `feuerwache_blaulicht` | Feuerwache: mehrere Dinge gleichzeitig (in Arbeit), Schritt 1 | Uno, Nano | – |
| `feuerwache_zwei_lichter` | Feuerwache: mehrere Dinge gleichzeitig (in Arbeit), Schritt 2 | Uno, Nano | – |
| `feuerwache_tor` | Feuerwache: mehrere Dinge gleichzeitig (in Arbeit), Schritt 3 | Uno, Nano, Nano Every | Servo 1.3.0 (Arduino) |
| `feuerwache` | Feuerwache: mehrere Dinge gleichzeitig (in Arbeit), ganzer Ablauf | Uno, Nano, Nano Every | Servo 1.3.0 (Arduino) |
| `bahnuebergang` | [Bahnübergang mit Arduino](https://starthardware.org/bahnuebergang-schranke-und-andreaskreuz-mit-arduino/) (Version 2, in Arbeit) | Uno, Nano, Nano Every | MobaTools 3.1.3 (MicroBahner) |
| `feuchte_rohwert` | [Arduino Feuchtigkeitssensor](https://starthardware.org/arduino-feuchtigkeitssensor/) (Rohwert) | Uno | – |
| `feuchte` | [Arduino Feuchtigkeitssensor](https://starthardware.org/arduino-feuchtigkeitssensor/) | Uno | – |
| `lcd_parallel` | [LCD am Arduino](https://starthardware.org/lcd/) (ohne I2C-Adapter) | Uno | LiquidCrystal 1.0.7 (Arduino) |
| `i2c_lcd` | [LCD am Arduino](https://starthardware.org/lcd/#i2c) | Uno | LiquidCrystal I2C 1.1.2 (Frank de Brabander) |
| `scanner` | [LCD am Arduino](https://starthardware.org/lcd/#i2c) (I2C-Scanner) | Uno | – |
| `lektion4` | [Lektion 4: Unser erster eigener Stromkreis](https://starthardware.org/lektion-4-unser-erster-eigener-stromkreis/) | Uno | – |
| `pwm_fade` | [PWM](https://starthardware.org/pwm/) | Uno | – |
| `serial_hallo` | [Arduino Serial Print](https://starthardware.org/arduino-serial-print/) (Beispiel 1) | Uno | – |
| `serial_millis` | [Arduino Serial Print](https://starthardware.org/arduino-serial-print/) (Beispiel 2) | Uno | – |
| `serial_balken` | [Arduino Serial Print](https://starthardware.org/arduino-serial-print/) (Beispiel 4) | Uno | – |
| `serial_plot` | [Arduino Serial Print](https://starthardware.org/arduino-serial-print/) | Uno | – |
| `serial_wait` | [Arduino Serial Print](https://starthardware.org/arduino-serial-print/) | Uno | – |
| `taster_led` | [Arduino und Taster](https://starthardware.org/arduino-und-taster/) | Uno | – |
| `taster_millis` | [Arduino und Taster](https://starthardware.org/arduino-und-taster/) | Uno | – |
| `taster_bounce` | [Arduino und Taster](https://starthardware.org/arduino-und-taster/) | Uno | Bounce2 2.71 (Thomas O Fredericks) |
| `cube01_led_an` | [Arduino im Unterricht](https://starthardware.org/arduino-unterricht/), Stunde 1 | Nano (Funduino Cube) | – |
| `cube02_ampel` | Arduino im Unterricht, Stunde 2 | Nano (Funduino Cube) | – |
| `cube03_melodie` | Arduino im Unterricht, Stunde 3 | Nano (Funduino Cube) | – |
| `cube04_fussgaengerampel` | Arduino im Unterricht, Stunde 4 | Nano (Funduino Cube) | – |
| `cube05_drehregler`, `cube05_dimmer` | Arduino im Unterricht, Stunde 5 | Nano (Funduino Cube) | – |
| `cube06_nachtlicht` | Arduino im Unterricht, Stunde 6 | Nano (Funduino Cube) | – |
| `cube07_alarmanlage` | Arduino im Unterricht, Stunde 7 | Nano (Funduino Cube) | – |
| `cube08_display` | Arduino im Unterricht, Stunde 8 | Nano (Funduino Cube) | SSD1306Ascii 1.3.5 (Bill Greiman) |
| `cube09_lueftungsampel` | Arduino im Unterricht, Stunde 9 | Nano (Funduino Cube) | DHT sensor library 1.4.7 (Adafruit), SSD1306Ascii 1.3.5 |
| `cube10_einparkhilfe`, `cube10_schallgeschwindigkeit` | Arduino im Unterricht, Stunde 10 | Nano (Funduino Cube) | – |
| `cube11_zeiger`, `cube11_thermometer` | Arduino im Unterricht, Stunde 11 | Nano (Funduino Cube) | Servo 1.3.0 (Arduino), DHT sensor library 1.4.7 |
| `cube12_ledring` | Arduino im Unterricht, Stunde 12 | Nano (Funduino Cube) | Adafruit NeoPixel 1.16.0 (Adafruit) |
| `cube13_codes`, `cube13_fernbedienung` | Arduino im Unterricht, Stunde 13 | Nano (Funduino Cube) | IRremote 4.7.1 (shirriff, z3t0, ArminJo) |
| `cube14_wasserwaage` | Arduino im Unterricht, Stunde 14 | Nano (Funduino Cube) | SSD1306Ascii 1.3.5 |
| `cube15_reaktionsspiel` | Arduino im Unterricht, Stunde 15 | Nano (Funduino Cube) | SSD1306Ascii 1.3.5 |

Die `cube…`-Sketche gehören zum Kurs für Lehrkräfte mit dem Funduino Cube. Die Pins sind fest
auf der Platine verdrahtet. Übersetzt, aber nicht am Cube getestet.

## So bekommst du einen Sketch

Am einfachsten kopierst du den Code aus dem Artikel. Dort hat jeder Codeblock einen Knopf zum Kopieren.

Hier auf GitHub geht es so: Ordner öffnen, die `.ino`-Datei anklicken, oben rechts auf das Symbol
„Download raw file“ klicken. Die Datei muss in einem Ordner mit demselben Namen liegen,
zum Beispiel `taster_led/taster_led.ino`. Sonst fragt die Arduino IDE beim Öffnen nach.

## Versionen

Die Artikel zeigen immer einen festen Stand, zum Beispiel `taster_led-v1`. So passt der Code zum Text,
auch wenn sich hier später etwas ändert. Die Stände findest du unter „Tags“.

Board-Pakete: `kerne.txt`. Prüfen auf dem eigenen Rechner:

```
./pruefe-alle.sh              # alle Sketche
./pruefe-alle.sh taster_led   # nur einen
```

## Fehler gefunden?

Schreib einen Kommentar unter den Artikel oder lege hier ein Issue an.

## Lizenz

MIT, siehe [LICENSE](LICENSE). Du darfst den Code frei verwenden, auch in eigenen Projekten.
