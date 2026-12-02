# Flashing the AC6965A

Everything here comes from the core's own upload script (`tools/jl_postbuild.py`), `boards.txt`,
`platform.txt` and its Linux notes (v3.1.0). I haven't flashed a real board, so treat the steps as
the core's documented behaviour, not as tested instructions.

## Two kinds of flash

| | When | What you need |
|---|---|---|
| Later flashes ("Arduino USB") | The chip already runs firmware built with this core, with **USB Boot** set to CDC Upload | Just the USB cable |
| First flash | A new chip, a board with factory firmware, or one that no longer runs this core | The chip must already be in its bootloader mode (`BR25UBOOT1.00`) |

The upload tool prints this itself: "For the first flash, use 'Online UBOOT' and trigger UBOOT."
**The core doesn't document how to put a factory chip into `BR25UBOOT1.00`.** Its messages mention a
"JieLi USB Updater dongle" or a board that is already in UBOOT mode. If your board came with
factory firmware, find out how its board vendor enters the JieLi bootloader before you start, and
remember that flashing replaces the factory firmware completely.

## 1. Install the core

Follow the [README](../README.md#setup): add the Boards Manager URL and install **JieLi BR25
Bluetooth Audio Boards** (the newest version; the projects here need v3.1.0).

On Linux, install the udev rules once so uploads work without `sudo`:

```bash
sudo ~/.arduino15/packages/jieli/hardware/br25/3.1.0/post_install.sh
sudo usermod -aG dialout,plugdev "$USER"     # then log out and back in
```

The rules give access to USB devices with vendor ID `4c4a` (the CDC serial port, and the SCSI device
the bootloader presents). The core needs `python3`.

## 2. Pick the board settings

In the Arduino IDE: **Tools > Board > JieLi AC6965A (BR25 - 512KB BT Audio)**, then:

| Menu | Setting for normal use |
|---|---|
| USB Boot | CDC Upload (Auto-UBOOT). Choose NONE only if you need USBDP/USBDM as plain pins |
| Bootloader Pin | Disabled, or a pin you can hold to GND at power-up as a recovery path |
| Board Type (Chip Key) | Auto. If detection fails, try BT_V1024 (key 0x3496) or Generic (no key) |
| UploadMethod | Arduino USB for later flashes. Online UBOOT for a chip already in bootloader mode. Package Only just builds `jl_isd.bin` |

See [core notes](core-notes.md) for the pin list behind Bootloader Pin.

## 3. Upload

1. Connect the board's USB port (USBDP/USBDM, pins 4 and 3). See the [wiring diagram](wiring.md).
2. Open a project folder, for example `blink-cdc`, and choose the serial port (`/dev/ttyACM0` on
   Linux).
3. Click **Upload**.

With "Arduino USB" the tool does this for you: it opens the serial port at 115200 baud, sends the
text `__JL_BOOT_UBOOT__` plus a newline, waits for the chip to re-appear as the bootloader, reads
the chip key, writes the firmware and reboots the chip.

## Upload from the command line

```bash
arduino-cli core install jieli:br25@3.1.0 \
  --additional-urls https://arduboard.nyaahibi.web.id/jieli/package_jieli_index.json

arduino-cli compile --fqbn jieli:br25:ac6965a blink-cdc

arduino-cli upload -p /dev/ttyACM0 \
  --fqbn jieli:br25:ac6965a:USBMode=cdc,UploadMethod=arduino_usb,BoardType=auto blink-cdc
```

The menu option names (`USBMode`, `UploadMethod`, `BoardType`) and their values come from
`boards.txt`; run `arduino-cli board details --fqbn jieli:br25:ac6965a` to list them. Upload needs
the build folder from `compile`, so compile first on the same machine.

## If the upload fails

- **"Port ... could not be opened"** and then a message about the bootloader: the chip may already be
  in `BR25UBOOT1.00` mode. That is expected when recovering a board; the tool carries on.
- **"Device offline" or "BR25UBOOT1.00 not detected":** the previous firmware wasn't flashed with USB
  Boot set to CDC Upload, you picked the wrong port, or this is a first flash (see the table
  above).
- **"Chip Key mismatch":** change Board Type to Auto, BT_V1024 or Generic to match your chip.
- **Linux permission errors:** install the udev rules and re-login so your user is in `dialout`
  and `plugdev`.
- **A sketch hangs and the serial port is gone:** if you chose a Bootloader Pin, hold that pin to
  GND while powering the board to get back into the bootloader, then upload again.
- **Manual trigger:** with a working CDC port you can also send `__JL_BOOT_UBOOT__` followed by a
  newline to restart the chip into the bootloader.

## Firmware built by GitHub Actions

The [workflow](../.github/workflows/build.yml) uploads each sketch's build output as an artifact
named `firmware-<sketch>` (download them from the run's page on GitHub). Each contains one file,
`<sketch>.ino.bin`, which is the core's packaged `jl_isd.bin` image: its size matches the "Sketch
uses" line in the build log (for example about 120 KB for `blink-cdc`, about 330 KB for
`bt-speaker`; the chip has 512 KB). The core describes this image as an offline image for an
external SPI NOR programmer. I haven't tested that, and the AC6965A's flash is inside the package, so
check that your board exposes the pins before trying it. The core's USB upload re-packs from the
build folder, so for ordinary USB flashing build locally as above.
