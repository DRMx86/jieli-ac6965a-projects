// Stereo tone generator for the JieLi AC6965A (BR25 core 3.0.6+).
//
// Uses the JieLiDAC library: up to 10 tones per channel, each with a 0 to 100 level,
// output on DACL / DACR (pins 11 and 12).
//
// Serial Monitor, 115200 baud, "Newline" line endings. Replace <hz> with a frequency
// and <lvl> with a level from 0 to 100 (optional, default 80):
//   s <hz> <lvl>   sine on both channels       q <hz> <lvl>   square
//   t <hz> <lvl>   triangle                    w <hz> <lvl>   sawtooth
//   n <lvl>        white noise                 x              stop
//   l <hz>         sine on the left only       r <hz>         sine on the right only
//   + / -          master volume up / down     ?              status

#include <JieLiDAC.h>

char lineBuf[32];

void printStatus() {
  Serial.print("[DAC] ");
  Serial.print(DAC.isGenerating() ? "generating" : "stopped");
  Serial.print(" | master volume ");
  Serial.print(DAC.getVolume());
  Serial.println("/30");
}

// Parse a decimal number such as "440" or "261.63". atof() is avoided on purpose: it links
// newlib's strtod, which needs calloc, and this SDK doesn't provide one (the build fails with
// "undefined reference to _calloc_r").
float parseDecimal(const char *s) {
  while (*s == ' ') s++;
  float value = 0.0f;
  while (*s >= '0' && *s <= '9') {
    value = value * 10.0f + (float)(*s - '0');
    s++;
  }
  if (*s == '.') {
    s++;
    float scale = 0.1f;
    while (*s >= '0' && *s <= '9') {
      value += (float)(*s - '0') * scale;
      scale *= 0.1f;
      s++;
    }
  }
  return value;
}

void handleLine(char *line) {
  char cmd = line[0];

  // Parse "<hz> <level>" after the command letter.
  char *rest = line + 1;
  float hz = parseDecimal(rest);
  while (*rest == ' ') rest++;
  while (*rest && *rest != ' ') rest++;
  int level = (*rest) ? atoi(rest) : 80;
  level = constrain(level, 0, 100);

  bool needsFrequency = (cmd == 's' || cmd == 'q' || cmd == 't' || cmd == 'w' || cmd == 'l' || cmd == 'r');
  if (needsFrequency && hz <= 0.0f) {
    Serial.println("[DAC] Give a frequency, for example: s 440 80");
    return;
  }

  if (cmd == 's') {
    DAC.sine(LR, hz, (uint8_t)level);
  } else if (cmd == 'q') {
    DAC.square(LR, hz, (uint8_t)level);
  } else if (cmd == 't') {
    DAC.triangle(LR, hz, (uint8_t)level);
  } else if (cmd == 'w') {
    DAC.sawtooth(LR, hz, (uint8_t)level);
  } else if (cmd == 'n') {
    DAC.noise(LR, (uint8_t)constrain(atoi(line + 1) > 0 ? atoi(line + 1) : 50, 0, 100));
  } else if (cmd == 'l') {
    DAC.sine(L, hz, (uint8_t)level);
  } else if (cmd == 'r') {
    DAC.sine(R, hz, (uint8_t)level);
  } else if (cmd == 'x') {
    DAC.stop_gen();
  } else if (cmd == '+') {
    uint8_t v = DAC.getVolume();
    DAC.setVolume(v < 28 ? v + 2 : 30);
  } else if (cmd == '-') {
    uint8_t v = DAC.getVolume();
    DAC.setVolume(v > 2 ? v - 2 : 0);
  } else if (cmd != '?') {
    Serial.println("[DAC] Commands: s q t w n l r x + - ?");
    return;
  }
  printStatus();
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);

  DAC.begin(48000, 22);        // sample rate, master volume 0..30
  DAC.sine(LR, 440, 60);       // start with a 440 Hz tone

  Serial.println("JieLi AC6965A tone generator ready. Send '?' for status.");
}

void loop() {
  if (Serial.available()) {
    size_t n = Serial.readBytesUntil('\n', lineBuf, sizeof(lineBuf) - 1);
    while (n > 0 && (lineBuf[n - 1] == '\r' || lineBuf[n - 1] == ' ')) n--;
    lineBuf[n] = '\0';
    if (n > 0) handleLine(lineBuf);
  }
  delay(20);
}
