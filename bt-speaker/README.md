# Bluetooth speaker

A Bluetooth audio receiver (A2DP with AAC and SBC) using the core's `JieLiBT` class. Pair a phone
with "AC6965A Speaker", play music, and listen on DACL / DACR (pins 11 and 12).

- LED on PC5: fast blink = waiting to pair, slow blink = playing, solid = connected and idle.
- Optional buttons to GND: PA4 play/pause, PA3 next, PB4 volume up, PB6 volume down.
- Serial commands (115200 baud): `e` next EQ preset, `+` / `-` volume, `p` play/pause, `n` next,
  `b` previous, `?` status. The core has 10-band hardware EQ presets: normal, rock, pop, classic,
  jazz, country and custom.
- An ESP32 can press the buttons for you: see [`esp32-link/gpio-buttons`](../esp32-link/gpio-buttons).

Needs core v3.0.2 or newer. Syntax-checked against the core headers; not run on hardware.
