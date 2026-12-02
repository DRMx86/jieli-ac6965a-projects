// USB media pad for the JieLi AC6965A (BR25 core 3.1.0+).
//
// Shows up on the computer as a keyboard/mouse/media device (JieLiHID, COMBO mode)
// and keeps USB serial active at the same time. Four buttons wired from the pin to GND:
//   PA4 (pin 5) play / pause     PA3 (pin 6) mute
//   PB4 (pin 15) volume up       PB6 (pin 14) volume down
//
// The LED on PC5 (pin 1) is lit while the computer has the HID device ready.

#include <JieLiHID.h>

JieLiHID MediaPad(COMBO);

const uint8_t BTN_PLAY = PA4;
const uint8_t BTN_MUTE = PA3;
const uint8_t BTN_VOL_UP = PB4;
const uint8_t BTN_VOL_DOWN = PB6;

bool pressed(uint8_t pin) {
  return digitalRead(pin) == LOW;
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BTN_PLAY, INPUT_PULLUP);
  pinMode(BTN_MUTE, INPUT_PULLUP);
  pinMode(BTN_VOL_UP, INPUT_PULLUP);
  pinMode(BTN_VOL_DOWN, INPUT_PULLUP);

  MediaPad.setName("AC6965A Media Pad");
  MediaPad.setManufacturer("DRMx86");
  MediaPad.begin();

  Serial.begin(115200);
  Serial.println("Media pad ready.");
}

void loop() {
  bool ready = MediaPad.isReady();
  digitalWrite(LED_BUILTIN, ready ? HIGH : LOW);

  if (ready) {
    if (pressed(BTN_PLAY)) {
      MediaPad.write(KEY_MEDIA_PLAY_PAUSE);
      Serial.println("[Media] play/pause");
      delay(250);
    } else if (pressed(BTN_MUTE)) {
      MediaPad.write(KEY_MEDIA_MUTE);
      Serial.println("[Media] mute");
      delay(250);
    } else if (pressed(BTN_VOL_UP)) {
      MediaPad.write(KEY_MEDIA_VOL_UP);
      Serial.println("[Media] volume up");
      delay(120);
    } else if (pressed(BTN_VOL_DOWN)) {
      MediaPad.write(KEY_MEDIA_VOL_DOWN);
      Serial.println("[Media] volume down");
      delay(120);
    }
  }

  delay(10);
}
