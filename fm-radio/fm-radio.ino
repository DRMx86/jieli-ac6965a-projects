// FM radio for JieLi AC6965A (BR25 core 3.0.3+), controlled over USB serial.
//
// UNTESTED: method names below are inferred from the core's 3.0.3 changelog
// (scanAll, setFrequency, nextStation, isScanning, getStation, setSensitivity,
// setStereo). Compare with File > Examples > FM > FM_Radio and adjust.
//
// Commands over serial:
//   f <MHz>   tune to a frequency, e.g. "f 101.1"
//   n         next station
//   s         scan all stations
//   v <0-3>   sensitivity
//   t <0-128> stereo setting
//   ?         show status

#include <JieLiFM.h>

void printHelp() {
  Serial.println("Commands: f <MHz> | n | s | v <0-3> | t <0-128> | ?");
}

void setup() {
  Serial.begin(115200);
  Radio.begin();  // may differ in the real library, check the FM_Radio example
  Serial.println("JieLi FM radio ready (87.5-108.0 MHz)");
  printHelp();
}

void loop() {
  if (Radio.isScanning()) {
    // Scan runs in the background; avoid blocking work while it progresses.
    delay(50);
    return;
  }

  if (!Serial.available()) return;

  char cmd = Serial.read();
  switch (cmd) {
    case 'f': {
      float mhz = Serial.parseFloat();
      if (mhz >= 87.5 && mhz <= 108.0) {
        Radio.setFrequency(mhz);
        Serial.print("Tuned to ");
        Serial.println(mhz, 1);
      } else {
        Serial.println("Frequency must be 87.5 to 108.0");
      }
      break;
    }
    case 'n':
      Radio.nextStation();
      Serial.println("Next station");
      break;
    case 's':
      Radio.scanAll();
      Serial.println("Scanning...");
      break;
    case 'v': {
      int level = Serial.parseInt();
      if (level >= 0 && level <= 3) {
        Radio.setSensitivity(level);
        Serial.print("Sensitivity ");
        Serial.println(level);
      } else {
        Serial.println("Sensitivity is 0 to 3");
      }
      break;
    }
    case 't': {
      int level = Serial.parseInt();
      if (level >= 0 && level <= 128) {
        Radio.setStereo(level);
        Serial.print("Stereo ");
        Serial.println(level);
      } else {
        Serial.println("Stereo is 0 to 128");
      }
      break;
    }
    case '?':
      Serial.print("Current station: ");
      Serial.println(Radio.getStation());
      break;
    default:
      break;  // ignore newlines and unknown characters
  }
}
