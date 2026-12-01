# Bluetooth speaker

Bluetooth audio receiver on the JieLi AC6965A using the core's `JieLiBT` library
(AAC/SBC with a 10-band hardware EQ).

## Status

Skeleton only. The library API wasn't available when this was set up. Start from
**File > Examples > Bluetooth** in the Arduino IDE, then port it into `bt-speaker.ino`.

## Planned features

- Pairable device name
- AAC with SBC fallback
- EQ presets (flat, bass boost, vocal, treble boost) switchable over serial
- Connection status over USB serial

## Hardware

- AC6965A board
- Amplifier plus speaker, or headphones, on the audio output
