# ESP32 to AC6965A serial wiring

Three wires, 3.3 V logic on both sides (the AC6965A's VDDIO is 3.3 V), so no level shifter is
needed.

| ESP32 | AC6965A | Direction |
|---|---|---|
| GPIO17 (TX) | pin 13, PB7 (UART1 RX, option A) | ESP32 to JieLi |
| GPIO16 (RX) | pin 14, PB6 (UART1 TX, option A) | JieLi to ESP32 |
| GND | pin 20, VSSIO | common ground |

GPIO16 and GPIO17 are the usual second serial port on the classic ESP32; any free pair works.
An alternative on the JieLi side is PC4 (pin 2) for TX and PC5 (pin 1) for RX on UART2.

## Cautions

- Don't use USBDM and USBDP (pins 3 and 4). They can act as UART1 pins, but the core uses them
  for USB upload and CDC serial.
- Power the AC6965A through VBAT (2.2-5.5 V) or LDO_IN (4.5-5.5 V). VDDIO (pin 18) is the chip's
  own 3.3 V rail, so don't drive it from the ESP32. See [pinout](pinout.md).
- Unconfirmed: whether the Arduino core exposes a hardware UART on PB6/PB7. Its `Serial` is USB
  CDC. Check the core's examples for a `Serial1` or a pin-mapping option before wiring.
- The datasheet lists no I2S pins, so digital audio can't be streamed from the ESP32 into this
  chip. Use serial control (for example FM tune commands) or analog audio.
