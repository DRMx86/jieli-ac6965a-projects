# AC6965A pinout (QSOP-24)

Chip: JieLi AC6965A (marked AC24BP24869-65A4). 32-bit pi32v2 DSP at 160 MHz, Bluetooth 5.1 + BLE,
512 KB (4 Mbit) internal flash, stereo audio DAC at 48 kHz, FM receiver (pin 21 FMIP), USB 2.0 OTG.

## Sources

- [AC6965A Datasheet V1.0 (PDF)](https://www.yunthinker.net/wp-content/uploads/2024/08/AC6965A-Datasheet-V1.0.pdf):
  the pin table below was checked against this.
- [Pinout chart from the Boards Manager site](https://arduboard.nyaahibi.web.id/jieli/pinout_ac6965a.jpg):
  seen only in a screenshot; the image itself could not be fetched.
- [manuals.plus datasheet page](https://manuals.plus/zhuhai-jieli/ac6965a-datasheet-manual):
  linked for reference, not verified (the page failed to load).

The datasheet has gaps: it doesn't cover boot, reset or download mode, and it lists no I2S pins.

## Supplies

| Pin | Range |
|---|---|
| VBAT | 2.2-5.5 V (typical 3.7 V) |
| LDO_IN | 4.5-5.5 V (typical 5.0 V), battery charger input |
| VDDIO | 2.2-3.6 V; the 3.3 V IO rail, up to 150 mA load |
| BT_AVDD | 1.3 V Bluetooth supply |

## Pins

Letters in brackets are the datasheet's alternate-function option (A, B, C, D, F).

| Pin | Name | Functions |
|---|---|---|
| 1 | PC5 | UART2 RX (D), SPI1 data out (B), I2C SDA (B), SD0 clock (A), ADC12, TMR1 |
| 2 | PC4 | UART2 TX (D), SPI1 clock (B), I2C SCL (B), SD0 command (A), ADC11, PWM1 |
| 3 | USBDM, shares PC3 | USB D- (pull-down); UART1 RX (D), SPI2 data out (B), I2C SDA (A), ADC14. PC3: UART0 TX/RX (D), SD0 data0 (A), CAP2 |
| 4 | USBDP | USB D+ (pull-down); UART1 TX (D), SPI2 clock (B), I2C SCL (A), ADC13 |
| 5 | PA4 | UART1 RTS, UART2 RX (A), SD0 command (C), AMUX0 right, PLNK_DAT1, ADC3, TMR4 |
| 6 | PA3 | UART1 CTS, UART2 TX (A), SD0 data (C), AMUX0 left, PLNK_SCLK, ADC2, PWM5 |
| 7 | PA2, shares PA0 | PA2: MIC_BIAS, SD0 clock (C), CAP3. PA0: UART1 TX (C), ADC0, CLKOUT0, SD power |
| 8 | MIC | Microphone input |
| 9 | DACVSS | DAC ground |
| 10 | VCOM | DAC common |
| 11 | DACL | Left audio output |
| 12 | DACR | Right audio output |
| 13 | PB7 | UART1 RX (A), SPI2 data out (A), I2C SDA (C), SD0 clock (F), AMUX1 right, ADC9, PWM5 |
| 14 | PB6 | UART1 TX (A), SPI2 clock (A), I2C SCL (C), SD0 command (F), AMUX1 left, ADC8, TMR3 |
| 15 | PB4 | UART2 TX/RX (C), SPI0 data2 (A), SD0 data0 (F), ADC7, CLKOUT1 |
| 16 | LDO_IN, shares PB5 | PB5 is high-voltage tolerant (5 V pull-up possible): UART0 TX/RX (C), SPI2 data in (A), PWM3, CAP1 |
| 17 | VBAT | Battery supply |
| 18 | VDDIO | 3.3 V IO rail |
| 19 | BT_AVDD | 1.3 V Bluetooth supply |
| 20 | VSSIO | Ground |
| 21 | FMIP | FM antenna input (87.5-108.0 MHz in the core) |
| 22 | BT_RF | 2.4 GHz antenna |
| 23 | BT_OSCI | Crystal in |
| 24 | BT_OSCO | Crystal out |

The datasheet lists PC3, PA0 and PB5 without their own pin numbers. The shared-pin assignments
above (3, 7 and 16) match the note on the site's pinout chart. The datasheet has a few apparent
typos (for example PA3's ADC channel), so confirm against your board before relying on them.

The Arduino core's `pins_arduino.h` labels pins 8 to 10 differently (VSSIO, VCOMO, DACVDD). The
datasheet table above is the one to trust. The core's Arduino names for the GPIO pins are in
[core notes](core-notes.md).

Peripherals listed: two SPI interfaces, one hardware I2C, three UARTs (UART0 to UART2, with DMA on
UART0 and UART1) and six timers.
