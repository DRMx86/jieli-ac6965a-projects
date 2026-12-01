// USB DAC / sound card for JieLi AC6965A (BR25 core 3.0.0+)
//
// SKELETON: the core provides the JieLiUSB library (UAC1 composite device) but its
// API was not available when this file was written. Open File > Examples > USB in the
// Arduino IDE, copy the setup calls from there, and fill in the TODOs below.

#include <JieLiUSB.h>

void setup() {
  Serial.begin(115200);

  // TODO: start the UAC1 audio device from the JieLiUSB example
  // TODO: set the USB product name shown to the host (e.g. "JieLi USB DAC")
  // TODO: decide whether to expose volume control to the host

  Serial.println("USB DAC skeleton running (not yet implemented)");
}

void loop() {
  // TODO: optional serial status output (sample rate, volume)
}
