# Core release notes (v3.0.0 to v3.1.0)

Source: the NyaaHibi Boards Manager site, https://arduboard.nyaahibi.web.id. The text below is
from the page's own changelog, pasted by the repo owner. Exact API signatures aren't listed, so
check them against the examples shipped with each version.

## Archives on the site

| File | Size |
|---|---|
| br25-3.0.0.tar.gz | 61.1 KB |
| br25-3.0.1.tar.gz | 63.2 KB |
| br25-3.0.2.tar.gz | 68.0 KB |
| br25-3.0.3.tar.gz | 69.8 KB |
| br25-3.0.4.tar.gz | 70.8 KB |
| br25-3.0.5.tar.gz | 71.0 KB |
| br25-3.0.6.tar.gz | 84.1 KB |
| br25-3.1.0.tar.gz | 359.6 KB |
| jieli-python-3.12.8-linux.tar.gz | 174 B (a shim, not a full Python) |
| jieli-python-3.12.8-win64.zip | 10.6 MB |
| jieli-sdk-1.0.0.tar.gz | 74.7 MB |
| jieli-toolchain-linux-2.5.3.tar.gz | 234.8 MB |
| jieli-toolchain-win-2.5.3.zip | 98.1 MB |

## v3.1.0: USB HID, BLE HID, USB Host Keyboard and BT Classic Serial (SPP)

- USB HID libraries `JieLiHID.h`, `Keyboard.h`, `Mouse.h`: keyboard, mouse, gamepad, media keys
  and raw HID, active together with USB CDC/UAC.
- BLE HID library `JieLiBLE_HID.h`: wireless keyboard, mouse, gamepad and combo over Bluetooth
  Low Energy.
- USB Host keyboard library `JieLiUSBHost.h`, with the examples `USB_Host_Keyboard_Monitor` and
  `Wired_to_BLE_Keyboard` (a bridge from a wired keyboard to BLE).
- Bluetooth Classic serial (SPP) library `JieLiBTSerial.h`, with the example `BT_Classic_Serial`.

## v3.0.6: JieLiDAC audio generator library (160 MHz) and full Miku demo

- `JieLiDAC.h`: multi-frequency stereo audio signal generator, up to 10 tones per L, R or LR
  channel, with a 0-100 attenuator. Calls: `DAC.sine()`, `DAC.square()`, `DAC.triangle()`,
  `DAC.sawtooth()`, `DAC.noise()`, `DAC.stop_gen()`, `DAC.write()`.
- Block-based 160 MHz DDS engine with continuous phase slots, an anti-click gain ramp (about
  2.6 ms) and FIFO pre-fill on boot.
- Examples: `DAC > Audio_Generator` and `DAC > Miku_by_Anamanaguchi` (bars 1-105, mono reactive
  L/R).

## v3.0.5: Windows SCSI auto chip-key uploader fix (status 0x02)

- Skips the `0xFC0A` probe in the new UBOOT1.00 MaskROM mode on Windows, so the USBSTOR driver
  doesn't hit CHECK CONDITION (status 0x02) before WRITE_MEMORY.
- Adds a 32-byte sense buffer to the Windows `SCSI_PASS_THROUGH_DIRECT` structure for transfer
  stability.

## v3.0.4: Embeddable Python bundle (zero-dependency Windows)

- Bundles the official Python 3.12.8 embeddable package (`jieli-python`) for Windows, plus a
  lightweight shim for Linux, so users can compile and upload in one click without installing
  Python.
- Fixed `sys.path` in `jl_postbuild.py` so local module imports work with the embeddable
  Python (`._pth`).

## v3.0.3: FM radio auto-start, scan progress and sensitivity

- FM audio starts through `fm_app_start()` without waiting for a `.wtg` tone file in flash.
- All `JieLiFM` actions run on the `app_core` task so auto-scan works smoothly.
- New `Radio.isScanning()`, `getStation()`, `setSensitivity(0..3)`, `setStereo(0..128)`, and scan
  progress in the `FM_Radio` example.

## v3.0.2: FM radio (JieLiFM) and two-way USB CDC

- `JieLiFM.h` for the internal FM receiver (pin 21 FMIP, 87.5-108.0 MHz), with the auto-modular
  profiles `fm_cdc` and `fm_off`.
- Two-way USB CDC on `HardwareSerial`: `available()`, `read()`, `peek()`, `readBytesUntil()`,
  `parseInt()`, `parseFloat()`, with a 256-byte RX ring buffer and Auto-UBOOT still supported.
- Basic > CDC became an interactive two-way demo; FM > FM_Radio added.

## v3.0.1: Linux native SG_IO flasher and cross-platform fixes

- Fixed offline `isd_download` mode and the pure-Python SG_IO flasher (JL_LoaderV2): one-click
  upload, automatic chip-key detection and auto-reboot on Linux.
- Fixed Linux toolchain paths and cleaned up the Examples menu (Basic, Bluetooth, USB).

## v3.0.0: Initial core v3

- Auto-modular SDK profiles (Generic MCU, USB DAC UAC1, Bluetooth Audio). Blink uses about 21%
  flash and 19% RAM.
- `JieLiBT` (AAC/SBC, 10-band hardware EQ), `JieLiUSB` (UAC1 composite), one-click USB CDC
  Auto-UBOOT, bootloader pin failsafe.
- One-click install on Windows and Linux through the Boards Manager.
