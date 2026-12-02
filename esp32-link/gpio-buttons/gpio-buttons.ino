// ESP32 pressing the buttons of the JieLi bt-speaker over plain wires.
//
// UNTESTED and NOT compiled: the ESP32 Arduino core wasn't available when this was written.
//
// The bt-speaker sketch reads its buttons with INPUT_PULLUP, so a press is the pin pulled to
// GND. Each ESP32 pin is driven open-drain: it either pulls the JieLi pin to GND or lets go.
// It never drives 3.3 V into the JieLi pin.
//
//   ESP32 GPIO25 -> AC6965A PA4 (pin 5)   play / pause
//   ESP32 GPIO26 -> AC6965A PA3 (pin 6)   next track
//   ESP32 GPIO27 -> AC6965A PB4 (pin 15)  volume up
//   ESP32 GPIO32 -> AC6965A PB6 (pin 14)  volume down
//   ESP32 GND    -> AC6965A VSSIO (pin 20)
//
// Serial Monitor (115200 baud, "Newline"): p = play/pause, n = next, + / - = volume.

const uint8_t PIN_PLAY = 25;
const uint8_t PIN_NEXT = 26;
const uint8_t PIN_VOL_UP = 27;
const uint8_t PIN_VOL_DOWN = 32;

void releasePin(uint8_t pin) {
  pinMode(pin, INPUT);  // high impedance, the JieLi pull-up holds the line high
}

void tap(uint8_t pin) {
  pinMode(pin, OUTPUT_OPEN_DRAIN);
  digitalWrite(pin, LOW);
  delay(120);  // longer than the bt-speaker's 30 ms debounce
  releasePin(pin);
  delay(60);
}

void setup() {
  Serial.begin(115200);
  releasePin(PIN_PLAY);
  releasePin(PIN_NEXT);
  releasePin(PIN_VOL_UP);
  releasePin(PIN_VOL_DOWN);
  Serial.println("Send p, n, + or -");
}

void loop() {
  if (!Serial.available()) return;

  char cmd = (char)Serial.read();
  if (cmd == 'p') tap(PIN_PLAY);
  else if (cmd == 'n') tap(PIN_NEXT);
  else if (cmd == '+') tap(PIN_VOL_UP);
  else if (cmd == '-') tap(PIN_VOL_DOWN);
}
