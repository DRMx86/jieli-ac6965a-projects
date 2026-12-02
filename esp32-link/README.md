# ESP32 link

Two ways to connect an ESP32 to a JieLi AC6965A running this core. Both ESP32 sketches are
untested and were not compiled (no ESP32 toolchain was available). The JieLi sketches they pair
with were syntax-checked against the core headers.

| Folder | Link | Pairs with |
|---|---|---|
| [`spp-client`](spp-client) | Wireless, two-way text over Bluetooth Classic serial | [`bt-serial-bridge`](../bt-serial-bridge) |
| [`gpio-buttons`](gpio-buttons) | Four wires that "press" the speaker's buttons | [`bt-speaker`](../bt-speaker) |

Why not a plain UART? The core's `Serial` is USB CDC for receiving. Its hardware UART is
transmit-only (default pin PB5). The core has no hardware UART receive pin, so an ESP32 can't
send serial data into the chip over two wires. See [wiring notes](../docs/esp32-wiring.md).
