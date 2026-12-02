# BLE media remote

The wireless version of [`usb-media-pad`](../usb-media-pad): the AC6965A advertises as a Bluetooth
Low Energy HID device ("AC6965A BLE Remote", `JieLiBLE_HID`). Pair it from a phone or computer.
Buttons to GND send media keys: PA4 play/pause, PA3 mute, PB4 volume up, PB6 volume down.

The LED on PC5 blinks while advertising and stays on when ready. Send `c` over USB serial to clear
all paired devices.

The API is the same as `JieLiHID`, so keyboard, mouse and gamepad sketches can switch between USB
and BLE by changing the header and the class name.

Needs core v3.1.0. Syntax-checked against the core headers; not run on hardware.
