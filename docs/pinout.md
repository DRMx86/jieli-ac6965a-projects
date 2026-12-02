# AC6965A pinout (QSOP-24)

Chip: JieLi AC6965A (marked AC24BP24869-65A4). 32-bit pi32v2 DSP at 160 MHz, Bluetooth 5.1 + BLE,
512 KB (4 Mbit) internal flash, stereo audio DAC at 48 kHz, FM receiver (pin 21 FMIP), USB 2.0 OTG,
VBAT 2.2-5.5 V.

Sources: the site's pinout chart (read from a screenshot, so small text may be misread) and the
[AC6965A datasheet on LCSC](https://atta.szlcsc.com/upload/public/pdf/source/20250327/A9F22782398440AD3AF4673834725ACF.pdf).
Check both against your own board.

## Shared pins

- Pin 3 is shared by USBDM and PC3.
- Pin 7 is shared by PA2 and PA0.
- Pin 16 is shared by LDO_IN and PB5 (5 V tolerant).

## Pins

| Pin | Name | Notes |
|---|---|---|
| 1 | PC5 | UART2 RX (option D), SPI1, I2C SDA B, ADC12, TMR1 |
| 2 | PC4 | UART2 TX (option D), SPI1, I2C SCL B, ADC11, PWM1 |
| 3 | USBDM / PC3 | USB D-; UART1 RX (D), I2C SDA A, ADC14 |
| 4 | USBDP | USB D+; UART1 TX (D), I2C SCL A, ADC13 |
| 5 | PA4 | UART1 RTS, UART2 RX (A), ADC3, TMR4 |
| 6 | PA3 | UART1 CTS, UART2 TX (A), ADC2, PWM5 |
| 7 | PA2 / PA0 | MIC_BIAS; UART1 TX (C), ADC0, CLKOUT0, SD power |
| 8 | MIC | Microphone input |
| 9 | DACVSS | DAC ground |
| 10 | VCOM | DAC common |
| 11 | DACL | Left audio output |
| 12 | DACR | Right audio output |
| 13 | PB7 | UART1 RX (A), SPI2, I2C SDA C, ADC9, PWM5 |
| 14 | PB6 | UART1 TX (A), SPI2, I2C SCL C, ADC8, TMR3 |
| 15 | PB4 | UART2 TX/RX (C), ADC7, CLKOUT1 |
| 16 | LDO_IN / PB5 | 4.5-5.5 V charger input, or 5 V tolerant GPIO (UART0 C, PWM3) |
| 17 | VBAT | 2.2-5.5 V power in |
| 18 | VDDIO | 3.3 V IO power |
| 19 | BT_AVDD | 1.3 V Bluetooth LDO output |
| 20 | VSSIO | Ground |
| 21 | FMIP | FM antenna input (87.5-108.0 MHz) |
| 22 | BT_RF | 2.4 GHz antenna |
| 23 | BT_OSCI | 24 MHz crystal in |
| 24 | BT_OSCO | 24 MHz crystal out |

Pin functions come from the datasheet text; the chart colours and labels were too small to confirm
every alternate function, so treat the alternates as a guide, not a guarantee.
