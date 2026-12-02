# JieLi AC6965A Projects

[![Build firmware](https://github.com/DRMx86/jieli-ac6965a-projects/actions/workflows/build.yml/badge.svg)](https://github.com/DRMx86/jieli-ac6965a-projects/actions/workflows/build.yml)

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

## Building with GitHub Actions

[`.github/workflows/build.yml`](.github/workflows/build.yml) builds every sketch on each push and
pull request, and uploads each firmware image as an artifact (`firmware-<sketch>`).

The JieLi core, its Clang toolchain and its SDK are **not** stored in this repository. `arduino-cli`
installs the pinned core version (`JIELI_CORE_VERSION` in the workflow) from the Boards Manager
index, the same way the Arduino IDE does, and checks the downloads against the index checksums. The
libraries the sketches include (`JieLiBT`, `JieLiFM`, `JieLiDAC` and so on) are part of that core,
so there is nothing extra to copy in. To build a different core version, change that one variable.

To build locally:

```bash
arduino-cli core install jieli:br25@3.1.0 \
  --additional-urls https://arduboard.nyaahibi.web.id/jieli/package_jieli_index.json
arduino-cli compile --fqbn jieli:br25:ac6965a fm-radio
```

## Status of the code

- **JieLi sketches:** all eight compile, link and package into a firmware image with the real
  JieLi toolchain on GitHub Actions (the badge above shows the latest result). They were first
  written from the core's headers and examples and syntax-checked on a PC; the real build then
  caught a link error that check could not see (`atof`, see [core notes](docs/core-notes.md)).
- **ESP32 sketches:** both compile with arduino-esp32 3.0.7 on CI.
- **Not tested:** nothing has been run on hardware, so behaviour, pin choices and the serial
  commands are unverified. Please report anything that misbehaves on a real board.

## Docs

- [Wiring diagram](docs/wiring.md): the pins each project uses, and the ESP32 links.
- [Flashing guide](docs/flashing.md): first flash vs later flashes, Linux permissions, menu settings,
  `arduino-cli upload`, and what the upload errors mean.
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
