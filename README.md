# JieLi AC6965A Projects

Starter projects for the JieLi AC6965A (BR25 family, 512KB Bluetooth audio SoC) using the
unofficial community Arduino core by NyaaHibi.

> Unofficial and non-commercial. Not affiliated with Zhuhai JieLi Technology Co., Ltd.
> The core wrapper and examples are MIT licensed; the toolchain and SDK are JieLi's proprietary binaries.

## Setup

1. Arduino IDE: **File > Preferences > Additional boards manager URLs**, add:
   `https://arduboard.nyaahibi.web.id/jieli/package_jieli_index.json`
2. **Tools > Board > Boards Manager**, install **JieLi BR25 Bluetooth Audio Boards** (latest tested: 3.0.3).
   This also downloads the toolchain (~100-250 MB) and SDK (~75 MB).
3. **Tools > Board**, choose **JieLi AC6965A (BR25 - 512KB BT Audio)**.
4. Open a project folder below and upload over USB (the core supports one-click upload with auto bootloader entry).

## Projects

| Folder | What it does | Status |
|---|---|---|
| [`blink-cdc`](blink-cdc) | GPIO blink plus two-way USB serial (CDC) demo | Based on documented Serial/GPIO support |
| [`fm-radio`](fm-radio) | Internal FM radio (87.5-108.0 MHz) controlled over serial | Method names inferred from the 3.0.3 changelog, verify |
| [`bt-speaker`](bt-speaker) | Bluetooth audio receiver with AAC/SBC and 10-band EQ | Skeleton, fill in from the core's Bluetooth examples |
| [`usb-dac`](usb-dac) | USB UAC1 sound card | Skeleton, fill in from the core's USB examples |

## Important: verify against the core's own examples

These sketches were written from the core's published changelog without access to its
source. Before relying on any of them, compare the library calls with the examples that ship
with the core under **File > Examples** (Basic, Bluetooth, USB, FM), and fix any mismatched
method names. Treat `fm-radio`, `bt-speaker` and `usb-dac` as untested.

## Notes

- Only the AC6965A is supported by the core.
- The FM antenna input is pin 21 (FMIP).
- Toolchain downloads come from a personal server; the Boards Manager verifies SHA-256 checksums.
