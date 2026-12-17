# Pico Motion Sensor

**A Raspberry Pi Pico that detects motion and shows it on a 16x2 I2C LCD display.**

## About

In this project I wired a PIR motion sensor and an I2C LCD display to a Raspberry Pi Pico.

When the sensor detects motion, the display says so. It also shows the sensor's raw value: HIGH (1) when it sees motion and LOW (0) when it doesn't.

## Wiring

| Device | Device pin | Pico pin | Physical pin |
|---|---|---|---|
| LCD (I2C backpack) | SDA | GP0 (I2C0 SDA) | 1 |
| LCD (I2C backpack) | SCL | GP1 (I2C0 SCL) | 2 |
| LCD (I2C backpack) | VCC | VBUS (5V from USB) | 40 |
| LCD (I2C backpack) | GND | GND | 38 |
| PIR motion sensor | OUT | GP28 | 34 |
| PIR motion sensor | VCC | VBUS (5V from USB) | 40 |
| PIR motion sensor | GND | GND | 38 |
| LED (with 220–330 Ω resistor) | Anode (long leg) | GP15 | 20 |
| LED (with 220–330 Ω resistor) | Cathode (short leg) | GND | any GND pin |

The LCD's I2C address is set in `lcd.h` (`_LCD_ADDR`, currently `0x27`). If the screen stays blank, check this address first.
