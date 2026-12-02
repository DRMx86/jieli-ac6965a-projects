// Blink + two-way USB serial demo for the JieLi AC6965A (BR25 core 3.0.2+).
//
// LED_BUILTIN is PC5 (pin 1). Open the Serial Monitor at 115200 baud with "Newline"
// line endings and send:
//   <number>  set the blink interval in milliseconds (for example 250)
//   r         reset the interval to 500 ms
//   ?         print the current interval

const unsigned long DEFAULT_INTERVAL = 500;

unsigned long interval = DEFAULT_INTERVAL;
unsigned long lastToggle = 0;
bool ledState = false;
char lineBuf[32];

void handleLine(char *line) {
  if (line[0] == '\0') return;

  if (line[0] == 'r') {
    interval = DEFAULT_INTERVAL;
    Serial.println("Interval reset to 500 ms");
  } else if (line[0] == '?') {
    Serial.print("Interval: ");
    Serial.print(interval);
    Serial.println(" ms");
  } else {
    long value = atol(line);
    if (value > 0) {
      interval = (unsigned long)value;
      Serial.print("Interval set to ");
      Serial.print(interval);
      Serial.println(" ms");
    } else {
      Serial.println("Send a number of milliseconds, 'r' or '?'");
    }
  }
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  Serial.setTimeout(50);
  Serial.println("Blink + CDC ready. Send a number (ms), 'r' or '?'.");
}

void loop() {
  if (Serial.available()) {
    size_t n = Serial.readBytesUntil('\n', lineBuf, sizeof(lineBuf) - 1);
    while (n > 0 && (lineBuf[n - 1] == '\r' || lineBuf[n - 1] == ' ')) n--;
    lineBuf[n] = '\0';
    handleLine(lineBuf);
  }

  unsigned long now = millis();
  if (now - lastToggle >= interval) {
    lastToggle = now;
    ledState = !ledState;
    digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
  }

  delay(5);
}
