# JieLi AC6965A Projects

Starter projects for the JieLi AC6965A (BR25 family, 512KB Bluetooth audio SoC) using the
unofficial community Arduino core by NyaaHibi. Latest core on the site: v3.1.0.

> Unofficial and non-commercial. Not affiliated with Zhuhai JieLi Technology Co., Ltd.
> The core wrapper and examples are MIT licensed; the toolchain and SDK are JieLi's proprietary binaries.

## Setup

1. Arduino IDE: **File > Preferences > Additional boards manager URLs**, add:
   `https://arduboard.nyaahibi.web.id/jieli/package_jieli_index.json`
2. **Tools > Board > Boards Manager**, install **JieLi BR25 Bluetooth Audio Boards** (use the newest
   version offered; v3.0.2 or later is needed for two-way serial and FM).
3. **Tools > Board**, choose **JieLi AC6965A (BR25 - 512KB BT Audio)**.
4. Open a project folder below and upload over USB (one-click upload with auto bootloader entry).

## Projects

| Folder | What it does | Status |
|---|---|---|
| [`blink-cdc`](blink-cdc) | GPIO blink plus two-way USB serial (CDC) demo | Plain GPIO and serial calls, untested |
| [`fm-radio`](fm-radio) | Internal FM radio (87.5-108.0 MHz) controlled over serial | Method names from the 3.0.3 changelog, untested |
| [`bt-speaker`](bt-speaker) | Bluetooth audio receiver with AAC/SBC and 10-band EQ | Skeleton |
| [`usb-dac`](usb-dac) | USB UAC1 sound card | Skeleton |

## Ideas enabled by newer core versions

These need the example sketches from the core before they can be written properly.

- **Tone generator** (v3.0.6, `JieLiDAC.h`): sine, square, triangle, sawtooth and noise with up to
  10 tones per channel. Start from `DAC > Audio_Generator`.
- **USB keyboard, mouse or gamepad** (v3.1.0, `JieLiHID.h`), usable together with USB serial.
- **BLE keyboard or gamepad** (v3.1.0, `JieLiBLE_HID.h`).
- **Wired-to-BLE keyboard bridge** (v3.1.0): start from `Wired_to_BLE_Keyboard`.
- **Bluetooth serial (SPP) terminal** (v3.1.0, `JieLiBTSerial.h`): start from `BT_Classic_Serial`.

## Docs

- [Core release notes (v3.0.0 to v3.1.0)](docs/core-versions.md)
- [AC6965A pinout](docs/pinout.md)
- [ESP32 to AC6965A wiring](docs/esp32-wiring.md)

## Important: verify against the core's own examples

These sketches were written from the core's published changelog without access to its source.
Before relying on any of them, compare the library calls with the examples that ship with the
core under **File > Examples**, and fix any mismatched method names. Treat all sketches here as
untested.

## Notes

- Only the AC6965A is supported by the core.
- Toolchain downloads come from a personal server; the Boards Manager verifies SHA-256 checksums.
- Release notes are from the site's changelog. The pinout was checked against the
  [AC6965A datasheet](https://www.yunthinker.net/wp-content/uploads/2024/08/AC6965A-Datasheet-V1.0.pdf);
  the site's [pinout chart](https://arduboard.nyaahibi.web.id/jieli/pinout_ac6965a.jpg) is linked
  from the pinout doc.
