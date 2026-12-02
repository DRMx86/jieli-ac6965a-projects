// Bluetooth Classic serial (SPP) bridge for the JieLi AC6965A (BR25 core 3.1.0+).
//
// Pair a phone ("Serial Bluetooth Terminal" on Android), a computer, or an ESP32
// (see ../esp32-link) with "AC6965A Serial". Text sent over Bluetooth is printed on the
// USB serial port, and text typed in the USB Serial Monitor is sent over Bluetooth.
//
// Commands sent over Bluetooth (each ends with a newline, or is sent after 80 ms of silence):
//   1     LED on (PC5, pin 1)
//   0     LED off
//   ping  replies "pong <uptime> ms"

#include <JieLiBTSerial.h>

char cmdBuf[48];
uint8_t cmdLen = 0;
unsigned long lastRxMs = 0;
bool lastConnected = false;

void runCommand(char *cmd) {
  if (strcmp(cmd, "1") == 0) {
    digitalWrite(LED_BUILTIN, HIGH);
    BTSerial.println("LED on");
  } else if (strcmp(cmd, "0") == 0) {
    digitalWrite(LED_BUILTIN, LOW);
    BTSerial.println("LED off");
  } else if (strcmp(cmd, "ping") == 0) {
    BTSerial.print("pong ");
    BTSerial.print(millis());
    BTSerial.println(" ms");
  } else if (cmd[0] != '\0') {
    BTSerial.print("unknown: ");
    BTSerial.println(cmd);
  }
}

void flushCommand() {
  if (cmdLen == 0) return;
  cmdBuf[cmdLen] = '\0';
  runCommand(cmdBuf);
  cmdLen = 0;
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  Serial.begin(115200);
  BTSerial.begin("AC6965A Serial");

  Serial.print("Bluetooth serial ready as: ");
  Serial.println(BTSerial.getName());
}

void loop() {
  bool connected = BTSerial.isConnected();
  if (connected != lastConnected) {
    lastConnected = connected;
    cmdLen = 0;
    Serial.println(connected ? "[BT] client connected" : "[BT] client disconnected");
  }

  // USB serial to Bluetooth.
  while (Serial.available() > 0) {
    int c = Serial.read();
    if (c < 0) break;
    if (connected) BTSerial.write((uint8_t)c);
  }

  // Bluetooth to USB serial, and collect commands.
  while (BTSerial.available() > 0) {
    int c = BTSerial.read();
    if (c < 0) break;
    Serial.write((uint8_t)c);
    lastRxMs = millis();

    if (c == '\r' || c == '\n') {
      flushCommand();
    } else if (cmdLen < sizeof(cmdBuf) - 1) {
      cmdBuf[cmdLen++] = (char)c;
    } else {
      cmdLen = 0;
    }
  }

  // Terminal apps set to "no newline": run the command after a short pause.
  if (cmdLen > 0 && millis() - lastRxMs >= 80) {
    flushCommand();
  }

  delay(5);
}
