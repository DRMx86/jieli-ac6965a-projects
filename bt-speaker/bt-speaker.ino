// Bluetooth speaker / audio receiver for JieLi AC6965A (BR25 core 3.0.0+)
//
// SKELETON: the core provides the JieLiBT library (AAC/SBC, 10-band hardware EQ)
// but its API was not available when this file was written. Open
// File > Examples > Bluetooth in the Arduino IDE, copy the setup calls from there,
// and fill in the TODOs below.

#include <JieLiBT.h>

void setup() {
  Serial.begin(115200);

  // TODO: initialise Bluetooth audio and set the device name (e.g. "JieLi Speaker")
  // TODO: choose codec preference (AAC / SBC)
  // TODO: apply an EQ preset using the 10-band hardware EQ
  //
  // Suggested presets to define once the EQ call is known:
  //   flat, bass boost, vocal, treble boost

  Serial.println("BT speaker skeleton running (not yet implemented)");
}

void loop() {
  // TODO: handle serial commands for EQ presets and connection status
}
