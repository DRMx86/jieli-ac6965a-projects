# Core notes (read from core v3.1.0)

Everything here was read from the core archives themselves (`boards.txt`, `pins_arduino.h`,
`README.md`, headers and examples), not from the website.

## Tools menu

| Menu | Choices |
|---|---|
| USB Boot | CDC Upload (Auto-UBOOT), or NONE (frees USBDP and USBDM) |
| Bootloader Pin | Disabled, or hold one pin to GND at boot to enter the bootloader: pin 1 (PC5), 2 (PC4), 5 (PA4), 6 (PA3), 7 (PA2), 7 alt (PA0), 13 (PB7), 14 (PB6), 15 (PB4) or 16 (PB5) |
| Board Type (Chip Key) | Auto (read the chip key and upload), BT_V1024 (key 0x3496), Generic (no key) |
| UploadMethod | Arduino USB (auto-reboot into UBOOT), Online UBOOT (`isd_download`), Package Only (`jl_isd.bin`) |

Codec and output choices are not menus any more. They are constructor arguments in the sketch:
`JieLiBT(AAC_ENABLE | AAC_DISABLE, STEREO | MONO_L | MONO_R, MIC_ON | MIC_OFF)`, and the same
`STEREO` / `MONO_L` / `MONO_R` choice for `JieLiUSB` and `JieLiFM`. Which libraries a sketch
includes decides what gets built (generic MCU, Bluetooth audio, USB DAC, FM, HID, and so on).

The `README.md` inside the core archive is out of date: it describes an older core with
Windows-only paths and menus that `boards.txt` no longer has.

## Pin names

`pins_arduino.h` defines PA0, PA2, PA3, PA4, PB4, PB5, PB6, PB7, PC3, PC4, PC5, USBDP and USBDM.
`LED_BUILTIN` is **PC5 (pin 1)**. Analog inputs: A0 = PA0, A1 = PA3, A2 = PA4, A3 = PB4,
A4 = PB6, A5 = PB7, A6 = PC4, A7 = PC5. In register-level SDK code `direction = 0` means output,
but the Arduino constants (`OUTPUT`, `INPUT`, `INPUT_PULLUP`, `INPUT_PULLDOWN`) work as usual.

The core's header comments label pins 8 to 10 as VSSIO, VCOMO and DACVDD. The datasheet and the
site's pinout chart say MIC, DACVSS and VCOM. Trust the datasheet ([pinout](pinout.md)).

## Serial

- `Serial` receives over USB CDC only (256-byte ring buffer). It supports `available`, `read`,
  `peek`, `readBytes`, `readBytesUntil`, `parseInt`, `parseFloat` and `setTimeout`.
- `Serial.begin(baud, txPin)` also starts a transmit-only UART0 on `txPin` (default PB5).
- Output written before the host opens the port is held in a 512-byte buffer.
- There is no `Serial1`.

## Toolchain limits

The compiler is Clang 4.0.1 for `pi32v2`, built with `-fno-exceptions -fno-rtti` and no full
`libstdc++`. Avoid exceptions, RTTI and heavy STL in sketches. Don't call `atof()` or `strtod()`:
they link newlib code that needs `calloc`, which the SDK doesn't provide, and the build fails with
`undefined reference to _calloc_r` (found by the CI build). `atoi`, `atol` and the `Stream` parsers
(`Serial.parseInt()`, `Serial.parseFloat()`) are fine. The flash limit is 512 KB and RAM
is about 136 KB; the build fails if the firmware is bigger than flash.

## Which libraries need which core version

Checked by compiling each sketch in this repo against every core archive (syntax only):

| Sketch | First core version it compiles on |
|---|---|
| blink-cdc, bt-speaker, usb-dac | 3.0.2 |
| dac-tone-generator | 3.0.6 |
| fm-radio, usb-media-pad, ble-media-remote, bt-serial-bridge | 3.1.0 |
