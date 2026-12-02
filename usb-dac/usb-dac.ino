// USB sound card for the JieLi AC6965A (BR25 core 3.0.0+).
//
// Plug the board into a computer and pick "AC6965A USB DAC" as the audio output
// (USB Audio Class 1.0, 16-bit, 48 kHz). Audio comes out of DACL / DACR
// (pins 11 and 12). USB CDC serial stays active for uploads and the commands below.
//
// The LED on PC5 (pin 1): solid = USB connected, fast blink = not connected.
//
// Serial Monitor, 115200 baud, "Newline" line endings:
//   + / -  volume up / down    e  next EQ preset    ?  status

#include <JieLiUSB.h>

// Stereo output, no USB microphone.
JieLiUSB UsbDac(STEREO, MIC_OFF);

bool ledState = false;

void printStatus() {
  Serial.print("[DAC] USB ");
  Serial.print(UsbDac.isConnected() ? "connected" : "not connected");
  Serial.print(" | volume ");
  Serial.print(UsbDac.getVolume());
  Serial.print("/");
  Serial.print(UsbDac.getMaxVolume());
  Serial.print(" | EQ ");
  Serial.println(UsbDac.getEQModeName());
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, LOW);

  // Name and manufacturer must be set before begin().
  UsbDac.nameuac("AC6965A USB DAC");
  UsbDac.setManufacturer("DRMx86");
  UsbDac.begin();

  Serial.begin(115200);
}

void loop() {
  // Restart the DAC if the host dropped it.
  if (UsbDac.isDACEnabled() && !UsbDac.isDACActive()) {
    UsbDac.begin();
  }

  if (UsbDac.isConnected()) {
    digitalWrite(LED_BUILTIN, HIGH);
  } else {
    ledState = !ledState;
    digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
  }

  if (Serial.available()) {
    char cmd = (char)Serial.read();
    if (cmd == '+') {
      uint8_t v = UsbDac.getVolume();
      if (v < UsbDac.getMaxVolume()) UsbDac.setVolume(v + 1);
      printStatus();
    } else if (cmd == '-') {
      uint8_t v = UsbDac.getVolume();
      if (v > 0) UsbDac.setVolume(v - 1);
      printStatus();
    } else if (cmd == 'e') {
      UsbDac.nextEQMode();
      printStatus();
    } else if (cmd == '?') {
      printStatus();
    }
  }

  delay(150);
}
