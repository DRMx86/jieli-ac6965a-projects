// Blink + two-way USB CDC serial demo for JieLi AC6965A (BR25 core 3.0.2+)
//
// Type a number in the Serial Monitor to set the blink interval in milliseconds.
// Type 'r' to reset to the default interval.

// Set this to the GPIO your LED is wired to if the board doesn't define LED_BUILTIN.
#ifndef LED_BUILTIN
#define LED_BUILTIN 0
#endif

const unsigned long DEFAULT_INTERVAL = 500;
unsigned long interval = DEFAULT_INTERVAL;
unsigned long lastToggle = 0;
bool ledState = false;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("Blink + CDC ready. Send a number (ms) or 'r' to reset.");
}

void loop() {
  if (Serial.available()) {
    if (Serial.peek() == 'r') {
      Serial.read();
      interval = DEFAULT_INTERVAL;
      Serial.println("Interval reset to 500 ms");
    } else {
      long value = Serial.parseInt();
      if (value > 0) {
        interval = (unsigned long)value;
        Serial.print("Interval set to ");
        Serial.print(interval);
        Serial.println(" ms");
      } else {
        Serial.read();  // discard an unrecognised byte
      }
    }
  }

  unsigned long now = millis();
  if (now - lastToggle >= interval) {
    lastToggle = now;
    ledState = !ledState;
    digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
  }
}
