// ESP32 side of a wireless link to the JieLi bt-serial-bridge sketch.
//
// UNTESTED and NOT compiled: the ESP32 Arduino core wasn't available when this was written.
// Needs a classic ESP32 (ESP32-S2, S3, C3 and C6 have no Bluetooth Classic / SPP).
//
// Flash the JieLi board with ../../bt-serial-bridge first. This sketch connects to it as a
// Bluetooth Classic serial client. Type in the ESP32's Serial Monitor (115200 baud, "Newline"):
//   1     LED on the JieLi board       0     LED off       ping   get "pong <uptime> ms"
// Anything the JieLi board sends back is printed here.

#include "BluetoothSerial.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled. Use a classic ESP32 board and the default partition scheme.
#endif

BluetoothSerial SerialBT;

const char *JIELI_NAME = "AC6965A Serial";

bool linkUp = false;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32-link", true);  // true = act as the connecting side (master)
  Serial.println("Connecting to the JieLi board...");
}

void loop() {
  if (!SerialBT.connected(200)) {
    if (linkUp) {
      linkUp = false;
      Serial.println("Link lost, reconnecting...");
    }
    if (SerialBT.connect(JIELI_NAME)) {
      linkUp = true;
      Serial.println("Connected to the JieLi board.");
    } else {
      Serial.println("Not found yet, retrying...");
      delay(2000);
    }
    return;
  }

  while (Serial.available()) SerialBT.write(Serial.read());
  while (SerialBT.available()) Serial.write(SerialBT.read());
}
