# Bluetooth serial bridge

Bluetooth Classic serial (SPP) on the AC6965A using the core's `JieLiBTSerial` class. Pair a phone
("Serial Bluetooth Terminal" on Android), a computer, or an ESP32 with "AC6965A Serial". Text goes
both ways between Bluetooth and USB serial. Commands over Bluetooth: `1` LED on, `0` LED off,
`ping` replies with the uptime.

For an ESP32 client, see [`esp32-link/spp-client`](../esp32-link/spp-client).

Needs core v3.1.0. Syntax-checked against the core headers; not run on hardware. The core's
`BT_Classic_Serial` example does the same with extra checks.
