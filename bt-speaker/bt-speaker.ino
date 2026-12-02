// Bluetooth speaker / audio receiver for the JieLi AC6965A (BR25 core 3.0.0+).
//
// Pair a phone with "AC6965A Speaker" and play music. Audio comes out of DACL / DACR
// (pins 11 and 12). The LED on PC5 (pin 1) shows the state:
//   fast blink = waiting to pair, slow blink = playing, solid = connected and idle.
//
// Optional buttons, wired from the pin to GND:
//   PA4 (pin 5) play / pause    PA3 (pin 6) next track
//   PB4 (pin 15) volume up      PB6 (pin 14) volume down
//
// Serial Monitor, 115200 baud, "Newline" line endings:
//   e  next EQ preset    +  volume up    -  volume down
//   p  play / pause      n  next         b  previous      ?  status

#include <JieLiBT.h>

// AAC and SBC, stereo output, microphone off (this is a speaker only).
JieLiBT SpeakerBT(AAC_ENABLE, STEREO, MIC_OFF);

const uint8_t BTN_PLAY = PA4;
const uint8_t BTN_NEXT = PA3;
const uint8_t BTN_VOL_UP = PB4;
const uint8_t BTN_VOL_DOWN = PB6;

unsigned long lastLedToggle = 0;
bool ledState = false;
bool lastConnected = false;

bool buttonPressed(uint8_t pin) {
  if (digitalRead(pin) == LOW) {
    delay(30);
    if (digitalRead(pin) == LOW) {
      while (digitalRead(pin) == LOW) delay(10);
      return true;
    }
  }
  return false;
}

void printStatus() {
  Serial.print("[BT] ");
  Serial.print(SpeakerBT.isConnected() ? "connected" : "waiting");
  Serial.print(" | ");
  Serial.print(SpeakerBT.isPlaying() ? "playing" : "idle");
  Serial.print(" | volume ");
  Serial.print(SpeakerBT.getVolume());
  Serial.print("/");
  Serial.print(SpeakerBT.getMaxVolume());
  Serial.print(" | EQ ");
  Serial.println(SpeakerBT.getEQModeName());
}

void togglePlay() {
  if (SpeakerBT.isPlaying()) SpeakerBT.pause();
  else SpeakerBT.play();
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BTN_PLAY, INPUT_PULLUP);
  pinMode(BTN_NEXT, INPUT_PULLUP);
  pinMode(BTN_VOL_UP, INPUT_PULLUP);
  pinMode(BTN_VOL_DOWN, INPUT_PULLUP);

  Serial.begin(115200);
  Serial.setTimeout(50);

  SpeakerBT.begin("AC6965A Speaker", 22);  // Bluetooth name, volume 0..30
  SpeakerBT.setEQMode(JL_EQ_NORMAL);       // JL_EQ_ROCK, POP, CLASSIC, JAZZ, COUNTRY, CUSTOM
}

void loop() {
  bool connected = SpeakerBT.isConnected();
  bool playing = SpeakerBT.isPlaying();

  if (connected != lastConnected) {
    lastConnected = connected;
    Serial.println(connected ? "[BT] Connected" : "[BT] Waiting to pair");
  }

  unsigned long now = millis();
  if (!connected) {
    if (now - lastLedToggle >= 200) {
      lastLedToggle = now;
      ledState = !ledState;
      digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
    }
  } else if (playing) {
    if (now - lastLedToggle >= 1000) {
      lastLedToggle = now;
      ledState = !ledState;
      digitalWrite(LED_BUILTIN, ledState ? HIGH : LOW);
    }
  } else {
    digitalWrite(LED_BUILTIN, HIGH);
  }

  if (buttonPressed(BTN_PLAY)) togglePlay();
  if (buttonPressed(BTN_NEXT)) SpeakerBT.next();
  if (buttonPressed(BTN_VOL_UP)) SpeakerBT.volumeUp();
  if (buttonPressed(BTN_VOL_DOWN)) SpeakerBT.volumeDown();

  if (Serial.available()) {
    char cmd = (char)Serial.read();
    if (cmd == 'e') {
      SpeakerBT.nextEQMode();
      printStatus();
    } else if (cmd == '+') {
      SpeakerBT.volumeUp();
      printStatus();
    } else if (cmd == '-') {
      SpeakerBT.volumeDown();
      printStatus();
    } else if (cmd == 'p') {
      togglePlay();
    } else if (cmd == 'n') {
      SpeakerBT.next();
    } else if (cmd == 'b') {
      SpeakerBT.prev();
    } else if (cmd == '?') {
      printStatus();
    }
  }

  delay(20);
}
