# USB media pad

The AC6965A appears to the computer as a USB HID device (`JieLiHID`, COMBO mode: keyboard, mouse
and media keys) while USB serial keeps working. Four buttons to GND send media keys:
PA4 play/pause, PA3 mute, PB4 volume up, PB6 volume down. The LED on PC5 is lit when the host has
the device ready.

The same library can also act as a pure keyboard, mouse, gamepad or raw HID device. See the core's
HID examples.

Needs core v3.1.0. Syntax-checked against the core headers; not run on hardware.
