# FM radio

Uses the AC6965A's built-in FM receiver (76.0 to 108.0 MHz) through the core's `JieLiFM` class,
controlled from the Serial Monitor.

Hardware: about 70 cm of wire on pin 21 (FMIP) through a 100 pF to 1 nF capacitor as the antenna,
and headphones or an amplifier on DACL / DACR (pins 11 and 12).

## Serial commands (115200 baud, "Newline")

| Command | Action |
|---|---|
| `f 101.2` | Tune to 101.2 MHz |
| `n` / `p` | Next / previous saved station |
| `u` / `d` | Step frequency up / down 0.1 MHz |
| `s` / `x` | Scan all stations / stop |
| `+` / `-` | Volume up / down |
| `m` | Mute toggle |
| `g 0..3` | Sensitivity (3 = maximum) |
| `t 0..128` | Stereo strength (0 = mono) |
| `?` | Status with RSSI and CNR |

Needs core v3.1.0 (`getRSSI` and `getCNR` don't exist in older cores). Syntax-checked against the
core headers; not run on hardware. The sketch follows the core's own `FM_Radio` example.
