// Bluetooth LE media remote for the JieLi AC6965A (BR25 core 3.1.0+).
//
// Same buttons and API as usb-media-pad, but wireless: the board advertises as a BLE HID
// device named "AC6965A BLE Remote". Pair it from a phone or computer's Bluetooth settings.
// Buttons are wired from the pin to GND:
//   PA4 (pin 5) play / pause     PA3 (pin 6) mute
//   PB4 (pin 15) volume up       PB6 (pin 14) volume down
//
// The LED on PC5 (pin 1) blinks while advertising and is solid once paired and ready.
// Send 'c' over USB serial to forget all paired devices.

#include <JieLiBLE_HID.h>

JieLiBLE_HID Remote(COMBO);

const uint8_t BTN_PLAY = PA4;
const uint8_t BTN_MUTE = PA3;
const uint8_t BTN_VOL_UP = PB4;
const uint8_t BTN_VOL_DOWN = PB6;

unsigned long lastBlink = 0;
bool ledState = false;

bool pressed(uint8_t pin) {
  return digitalRead(pin) == LOW;
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BTN_PLAY, INPUT_PULLUP);
  pinMode(BTN_MUTE, INPUT_PULLUP);
  pinMode(BTN_VOL_UP, INPUT_PULLUP);
  pinMode(BTN_VOL_DOWN, INPUT_PULLUP);

  Serial.begin(115200);

  Remote.setManufacturer("DRMx86");
  Remote.setBatteryLevel(100);
  Remote.begin("AC6965A BLE Remote");
}

void loop() {
  if (Serial.available() && Serial.read() == 'c') {
    Remote.clearBonds();
    Serial.println("[BLE] Cleared paired devices");
  }

  if (!Remote.isReady()) {
    if (millis() - lastBlink >= 300) {
      lastBlink = millis();
      ledState = !ledState;
      digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
    }
    delay(20);
    return;
  }

  digitalWrite(LED_BUILTIN, HIGH);

  if (pressed(BTN_PLAY)) {
    Remote.write(KEY_MEDIA_PLAY_PAUSE);
    delay(300);
  } else if (pressed(BTN_MUTE)) {
    Remote.write(KEY_MEDIA_MUTE);
    delay(300);
  } else if (pressed(BTN_VOL_UP)) {
    Remote.write(KEY_MEDIA_VOL_UP);
    delay(150);
  } else if (pressed(BTN_VOL_DOWN)) {
    Remote.write(KEY_MEDIA_VOL_DOWN);
    delay(150);
  }

  delay(10);
}
