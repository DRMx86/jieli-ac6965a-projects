# JieLi AC6965A Projects

Starter projects for the JieLi AC6965A (BR25 family, 512KB Bluetooth audio SoC) using the
unofficial community Arduino core by NyaaHibi. Written against core v3.1.0, the newest on the site.

> Unofficial and non-commercial. Not affiliated with Zhuhai JieLi Technology Co., Ltd.
> The core wrapper and examples are MIT licensed; the toolchain and SDK are JieLi's proprietary binaries.

## Setup

1. Arduino IDE: **File > Preferences > Additional boards manager URLs**, add:
   `https://arduboard.nyaahibi.web.id/jieli/package_jieli_index.json`
2. **Tools > Board > Boards Manager**, install **JieLi BR25 Bluetooth Audio Boards**. Install the
   newest version: some projects below need v3.1.0.
3. **Tools > Board**, choose **JieLi AC6965A (BR25 - 512KB BT Audio)**.
4. Open a project folder and upload over USB. Leave **USB Boot** on CDC Upload (Auto-UBOOT).

## Projects

| Folder | What it does | Core |
|---|---|---|
| [`blink-cdc`](blink-cdc) | LED blink with two-way USB serial | 3.0.2+ |
| [`bt-speaker`](bt-speaker) | Bluetooth audio receiver (AAC/SBC) with hardware EQ | 3.0.2+ |
| [`usb-dac`](usb-dac) | USB sound card (UAC1, 16-bit, 48 kHz) | 3.0.2+ |
| [`dac-tone-generator`](dac-tone-generator) | Stereo sine/square/triangle/sawtooth/noise generator | 3.0.6+ |
| [`fm-radio`](fm-radio) | Built-in FM radio, 76 to 108 MHz, serial control | 3.1.0 |
| [`usb-media-pad`](usb-media-pad) | USB HID media keys from four buttons | 3.1.0 |
| [`ble-media-remote`](ble-media-remote) | The same as a Bluetooth LE HID remote | 3.1.0 |
| [`bt-serial-bridge`](bt-serial-bridge) | Bluetooth Classic serial (SPP) to USB serial bridge | 3.1.0 |
| [`esp32-link`](esp32-link) | ESP32 sketches that talk to the projects above | n/a |

The core also has USB host keyboard support (`JieLiUSBHost`, with a wired-to-BLE keyboard bridge
example), gamepad and raw HID modes, and I2C and SPI examples. They aren't wrapped as projects here.

## Status of the code

Every JieLi sketch was written from the core's own headers and examples and **syntax-checked on a
PC with `g++ -fsyntax-only` against the real core headers** (and against each older core version to
find the minimum). That catches wrong method names and argument types. It does **not** compile or
link for the chip, and nothing has been run on hardware. The two ESP32 sketches were not compiled
at all. Please report anything that fails with the real toolchain.

## Docs

- [Core notes](docs/core-notes.md): Tools menus, bootloader pin options, pin names, `Serial`
  behaviour and toolchain limits.
- [Core release notes (v3.0.0 to v3.1.0)](docs/core-versions.md)
- [AC6965A pinout](docs/pinout.md)
- [ESP32 to AC6965A wiring](docs/esp32-wiring.md)

## Notes

- Only the AC6965A is supported by the core.
- Toolchain downloads come from a personal server; the Boards Manager verifies SHA-256 checksums.
- Release notes are from the site's changelog. The pinout was checked against the
  [AC6965A datasheet](https://www.yunthinker.net/wp-content/uploads/2024/08/AC6965A-Datasheet-V1.0.pdf);
  the site's [pinout chart](https://arduboard.nyaahibi.web.id/jieli/pinout_ac6965a.jpg) is linked
  from the pinout doc.
