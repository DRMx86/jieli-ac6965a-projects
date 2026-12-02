# ESP32 to AC6965A wiring

Read this before wiring anything. An earlier version of this page showed a two-way UART on
PB6/PB7. That doesn't work with this core, and it has been replaced.

## What the core actually provides (checked in core v3.1.0)

- `Serial` receives only over USB CDC (USBDP/USBDM). `Serial.begin(baud, txPin)` also starts a
  transmit-only UART0 on `txPin`, default **PB5 (pin 16)**. The receive pin is set to none
  (`PIN_SERIAL_RX` is -1). Everything printed with `Serial.print` goes out of both the UART TX pin
  and USB CDC.
- There is no `Serial1` and no hardware UART receive.

So an ESP32 can hear the AC6965A on one wire, but can't talk back over a serial wire.

## Option A: listen to the AC6965A's serial output (one wire plus ground)

| AC6965A | ESP32 | Direction |
|---|---|---|
| pin 16, PB5 (UART TX, 115200 by default) | GPIO16 (UART2 RX) | JieLi to ESP32 |
| pin 20, VSSIO (GND) | GND | common ground |

Both sides are 3.3 V logic. On the ESP32 use `Serial2.begin(115200, SERIAL_8N1, 16, -1)`.

Caution: PB5 is also the 1-wire bootloader input. Don't hold it low during power-up unless you
want the chip to enter the UBOOT bootloader. An idle ESP32 RX input is fine.

## Option B: wireless two-way link with Bluetooth Classic serial

Flash [`bt-serial-bridge`](../bt-serial-bridge) on the AC6965A and
[`esp32-link/spp-client`](../esp32-link/spp-client) on a classic ESP32. No wires except power.
ESP32-S2, S3, C3 and C6 don't support Bluetooth Classic.

## Option C: ESP32 pretends to press buttons (four wires plus ground)

The speaker, FM and media sketches read buttons with `INPUT_PULLUP`. An ESP32 pin driven open-drain
can pull those pins low like a button. See [`esp32-link/gpio-buttons`](../esp32-link/gpio-buttons).

| ESP32 | AC6965A | Use in bt-speaker |
|---|---|---|
| GPIO25 | pin 5, PA4 | play / pause |
| GPIO26 | pin 6, PA3 | next track |
| GPIO27 | pin 15, PB4 | volume up |
| GPIO32 | pin 14, PB6 | volume down |
| GND | pin 20, VSSIO | ground |

## Power and other cautions

- Power the AC6965A through VBAT (2.2-5.5 V) or LDO_IN (4.5-5.5 V). VDDIO (pin 18) is the chip's
  own 3.3 V rail, so don't drive it from the ESP32. See [pinout](pinout.md).
- Don't use USBDM and USBDP (pins 3 and 4) for anything else: the core uses them for upload and
  USB serial.
- The datasheet lists no I2S pins, so digital audio can't be streamed from the ESP32 into this
  chip. Use control links (above) or analog audio.
- The core's I2C and SPI examples are bit-banged masters. The AC6965A can't be an I2C slave with
  this core.
