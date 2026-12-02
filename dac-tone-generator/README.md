# DAC tone generator

A stereo signal generator using the core's `JieLiDAC` library: sine, square, triangle, sawtooth
and white noise, up to 10 tones per channel with a 0 to 100 level each, on DACL / DACR
(pins 11 and 12).

Serial commands (115200 baud, "Newline"): `s 440 80` sine at 440 Hz and level 80, `q`, `t`, `w`
for square, triangle and sawtooth, `n 50` noise, `l 440` / `r 440` left or right only, `x` stop,
`+` / `-` master volume, `?` status.

The sketch uses only the tone calls (`sine`, `square`, `triangle`, `sawtooth`, `noise`,
`stop_gen`). The library also has raw PCM output (`DAC.write`); see the core's `Audio_Generator`
and `Miku_by_Anamanaguchi` examples.

Needs core v3.0.6 or newer. Syntax-checked against the core headers; not run on hardware.
