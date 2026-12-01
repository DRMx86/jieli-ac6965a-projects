# FM radio

Uses the AC6965A's internal FM receiver (87.5-108.0 MHz, antenna on pin 21 / FMIP) through
the core's `JieLiFM` library, controlled from a serial terminal.

## Status

Untested. Method names (`scanAll`, `setFrequency`, `nextStation`, `isScanning`, `getStation`,
`setSensitivity(0..3)`, `setStereo(0..128)`) come from the 3.0.3 changelog. Compare with
**File > Examples > FM > FM_Radio** and fix any signature differences.

## Serial commands (115200 baud)

| Command | Action |
|---|---|
| `f 101.1` | Tune to 101.1 MHz |
| `n` | Next station |
| `s` | Scan all stations |
| `v 0-3` | Sensitivity |
| `t 0-128` | Stereo setting |
| `?` | Show current station |

## Hardware

- AC6965A board
- A wire or headphone cable as the FM antenna on pin 21
- Headphones or an amplifier on the audio output
