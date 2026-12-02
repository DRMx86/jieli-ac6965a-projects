// FM radio for the JieLi AC6965A (BR25 core 3.0.3+), controlled over USB serial.
//
// Antenna: about 70 cm of wire on pin 21 (FMIP) through a 100 pF to 1 nF capacitor.
// Audio comes out of DACL / DACR (pins 11 and 12).
//
// Serial Monitor, 115200 baud, "Newline" line endings:
//   f 101.2   tune to a frequency (76.0 to 108.0 MHz)
//   n / p     next / previous saved station
//   u / d     step the frequency up / down by 0.1 MHz
//   s         scan all stations        x   stop scan
//   + / -     volume up / down         m   mute toggle
//   g 0..3    sensitivity (0 strict, 3 maximum)
//   t 0..128  stereo strength (0 = mono)
//   ?         status

#include <JieLiFM.h>

JieLiFM Radio(STEREO);

char lineBuf[32];
bool wasScanning = false;
uint32_t scanStartMs = 0;

void printStatus() {
  uint16_t raw = Radio.getFreqRaw();
  Serial.print("[FM] ");
  Serial.print(raw / 100);
  Serial.print('.');
  Serial.print((raw % 100) / 10);
  Serial.print(" MHz | station #");
  Serial.print(Radio.getStation());
  Serial.print(" | volume ");
  Serial.print(Radio.getVolume());
  Serial.print(" | RSSI ");
  Serial.print(Radio.getRSSI());
  Serial.print(" dBm | CNR ");
  Serial.print(Radio.getCNR());
  Serial.println(" dB");
}

void startScan() {
  if (Radio.isScanning()) {
    Serial.println("[FM] Already scanning, send 'x' to stop.");
    return;
  }
  Serial.println("[FM] Scanning 76.0 to 108.0 MHz...");
  scanStartMs = millis();
  Radio.scanAll();
  // The scan is queued to another task, so wait briefly for it to start.
  for (int i = 0; i < 20 && !Radio.isScanning(); i++) delay(5);
  wasScanning = true;
}

// Parse a frequency such as "101.2" into 10 kHz units (10120). Returns 0 if there are no digits.
// atof() is avoided on purpose: it links newlib's strtod, which needs calloc, and this SDK
// doesn't provide one (the build fails with "undefined reference to _calloc_r").
uint16_t parseFreqRaw(const char *s) {
  while (*s == ' ') s++;
  uint32_t whole = 0;
  bool any = false;
  while (*s >= '0' && *s <= '9') {
    whole = whole * 10 + (uint32_t)(*s - '0');
    any = true;
    if (whole > 1000) return 0;
    s++;
  }
  uint32_t frac = 0;
  if (*s == '.') {
    s++;
    for (int digits = 0; digits < 2; digits++) {
      frac *= 10;
      if (*s >= '0' && *s <= '9') {
        frac += (uint32_t)(*s - '0');
        any = true;
        s++;
      }
    }
  }
  return any ? (uint16_t)(whole * 100 + frac) : 0;
}

void handleLine(char *line) {
  char cmd = line[0];
  const char *arg = line + 1;

  if (cmd == 'f') {
    uint16_t raw = parseFreqRaw(arg);
    if (raw >= 7600 && raw <= 10800) {
      Radio.setFreqRaw(raw);
      delay(80);
      printStatus();
    } else {
      Serial.println("[FM] Use f 76.0 to f 108.0");
    }
  } else if (cmd == 'n') {
    Radio.nextStation();
    delay(60);
    printStatus();
  } else if (cmd == 'p') {
    Radio.prevStation();
    delay(60);
    printStatus();
  } else if (cmd == 'u') {
    Radio.nextFreq();
    delay(60);
    printStatus();
  } else if (cmd == 'd') {
    Radio.prevFreq();
    delay(60);
    printStatus();
  } else if (cmd == 's') {
    startScan();
  } else if (cmd == 'x') {
    Radio.stopScan();
    wasScanning = false;
    delay(60);
    Serial.println("[FM] Scan stopped.");
    printStatus();
  } else if (cmd == '+') {
    Radio.volumeUp();
    delay(40);
    printStatus();
  } else if (cmd == '-') {
    Radio.volumeDown();
    delay(40);
    printStatus();
  } else if (cmd == 'm') {
    Radio.playPause();
    Serial.println("[FM] Mute toggled");
  } else if (cmd == 'g') {
    int level = constrain(atoi(arg), 0, 3);
    Radio.setSensitivity((uint8_t)level);
    Serial.print("[FM] Sensitivity ");
    Serial.println(level);
  } else if (cmd == 't') {
    int level = constrain(atoi(arg), 0, 128);
    Radio.setStereo((uint8_t)level);
    Serial.print("[FM] Stereo ");
    Serial.println(level);
  } else if (cmd == '?') {
    printStatus();
  }
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);

  Radio.begin(101.2f, 20);   // start frequency in MHz, volume 0..30
  Radio.setSensitivity(2);   // 0 strict, 1 normal, 2 high, 3 maximum
  Radio.setStereo(0);        // 0 = mono (clearest on weak signals), 1..128 = stereo

  Serial.println("JieLi AC6965A FM radio ready. Send '?' for status.");
}

void loop() {
  if (Serial.available()) {
    size_t n = Serial.readBytesUntil('\n', lineBuf, sizeof(lineBuf) - 1);
    while (n > 0 && (lineBuf[n - 1] == '\r' || lineBuf[n - 1] == ' ')) n--;
    lineBuf[n] = '\0';
    if (n > 0) handleLine(lineBuf);
  }

  bool scanning = Radio.isScanning();
  if (wasScanning && !scanning) {
    wasScanning = false;
    uint32_t elapsed = millis() - scanStartMs;
    Serial.print("[FM] Scan finished in ");
    Serial.print(elapsed / 1000);
    Serial.print(" s. Stations found: ");
    Serial.println(Radio.getStation());
    printStatus();
  }

  delay(20);
}
