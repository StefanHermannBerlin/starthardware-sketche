// Funduino Cube, Stunde 13, Teil 1: Codes der Fernbedienung herausfinden
// Der IR-Empfänger (Nr. 8) empfängt die Signale der Fernbedienung.
// Im seriellen Monitor (9600 Baud) erscheint für jede Taste ihr Code.
// Bibliothek: IRremote (shirriff, z3t0, ArminJo), getestet mit Version 4.7.1 beim Übersetzen.

#include <IRremote.hpp>

const int irPin = 2;   // IR-Empfänger an D2

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(irPin, ENABLE_LED_FEEDBACK);   // die LED am Nano blinkt bei jedem Empfang
  Serial.println("Druecke eine Taste auf der Fernbedienung.");
}

void loop() {
  if (IrReceiver.decode()) {
    if (IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT) {
      // Taste wird gehalten: Wiederholung, nicht ausgeben
    } else {
      Serial.print("Protokoll: ");
      Serial.print(getProtocolString(IrReceiver.decodedIRData.protocol));
      Serial.print("   Code: ");
      Serial.println(IrReceiver.decodedIRData.command);
    }
    IrReceiver.resume();   // bereit für das nächste Signal
  }
}
