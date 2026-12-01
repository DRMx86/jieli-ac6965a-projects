# Blink + CDC serial

Basic GPIO blink with a two-way USB serial demo. Send a number in the Serial Monitor to set
the blink interval in milliseconds, or `r` to reset to 500 ms.

If your board doesn't define `LED_BUILTIN`, edit the `#define` at the top of `blink-cdc.ino`
to the GPIO your LED uses. Two-way CDC (`Serial.available`, `read`, `parseInt`) needs core
3.0.2 or newer.
