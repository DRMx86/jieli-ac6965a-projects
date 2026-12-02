# USB DAC

A USB sound card (USB Audio Class 1.0, 16-bit, 48 kHz) using the core's `JieLiUSB` class. The
computer sees "AC6965A USB DAC"; audio comes out of DACL / DACR (pins 11 and 12). USB serial stays
active at the same time.

- LED on PC5: solid = USB connected, blinking = not connected.
- Serial commands (115200 baud): `+` / `-` volume, `e` next EQ preset, `?` status.

Needs core v3.0.2 or newer. Syntax-checked against the core headers; not run on hardware.
