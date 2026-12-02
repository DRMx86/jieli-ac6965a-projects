# Blink + CDC serial

Blinks the LED on PC5 (pin 1, `LED_BUILTIN`) and takes commands over USB serial. Open the Serial
Monitor at 115200 baud with "Newline" line endings, then send a number of milliseconds to change
the blink interval, `r` to reset it to 500 ms, or `?` to print it.

Needs core v3.0.2 or newer (two-way USB serial). Syntax-checked against the core headers; not run
on hardware.
