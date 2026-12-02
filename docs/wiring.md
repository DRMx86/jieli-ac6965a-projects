# Wiring

![AC6965A project wiring](img/wiring-project.svg)

The diagram shows only the pins the example projects use. It isn't a bare-chip schematic: supply
decoupling, crystal load capacitors and RF matching come from your board or module design. Pin
functions come from the [datasheet](pinout.md).

## Which pins each project uses

| Project | Pins used |
|---|---|
| All projects | USB on pin 3 (USBDM) and pin 4 (USBDP) for upload and serial; power on VBAT (pin 17) and ground (pin 20); LED on PC5 (pin 1) |
| `blink-cdc` | LED only |
| `bt-speaker` | Audio out on DACL (pin 11) and DACR (pin 12). Optional buttons to GND: PA4 play/pause, PA3 next, PB4 volume up, PB6 volume down |
| `usb-dac` | Audio out on DACL and DACR |
| `dac-tone-generator` | Audio out on DACL and DACR |
| `fm-radio` | FM antenna on FMIP (pin 21) through a 100 pF to 1 nF capacitor; audio out on DACL and DACR |
| `usb-media-pad` | Buttons to GND: PA4 play/pause, PA3 mute, PB4 volume up, PB6 volume down |
| `ble-media-remote` | The same four buttons as `usb-media-pad` |
| `bt-serial-bridge` | LED only; the link is over Bluetooth |

Buttons are read with `INPUT_PULLUP`, so a press connects the pin to GND. No external pull-up is
needed.

## ESP32 links

![ESP32 to AC6965A links](img/wiring-esp32.svg)

The core's `Serial` can only receive over USB, so a plain two-wire serial link to an ESP32 isn't
possible. The diagram shows the three options that are. See [ESP32 wiring](esp32-wiring.md) for the
reasoning and cautions.

## Power

- VBAT (pin 17) takes 2.2 to 5.5 V. A single Li-ion cell or a 5 V USB supply is within range.
- LDO_IN (pin 16, shared with PB5) is the 4.5 to 5.5 V charger input. If you use it for charging,
  PB5 serial output isn't available.
- VDDIO (pin 18) and BT_AVDD (pin 19) are outputs of the chip. Don't drive them.
