#include "lcd.h"
#include "hardware/i2c.h"



void LCD::set_cursor(uint8_t col, uint8_t row) {
    // Set the cursor position on the LCD
    _cmd(0x80 | (col + (row ? 0x40 : 0x00)));
}
void LCD::init() {
    sleep_ms(50);
    _lcd_ok = true;
    _send_nibble(0x30, 0); sleep_ms(5);
    _send_nibble(0x30, 0); sleep_us(150);
    _send_nibble(0x30, 0);
    _send_nibble(0x20, 0);
    _cmd(0x28);
    _cmd(0x0C);
    _cmd(0x06);
    _cmd(0x01); 
    sleep_ms(2);
}

// Print one row, padded to 16 chars so old text is erased
void LCD::line(int row, const char* text) {
    char buf[17];
    snprintf(buf, sizeof(buf), "%-16.16s", text);
    set_cursor(0, row);
    print(buf);
}

void LCD::print(const char* s) { while (*s) _write_char(*s++); }

void LCD::_cmd(uint8_t c) { _send(c, 0); }

void LCD::_write_char(char c)  { _send(c, 1); }

void LCD::_send(uint8_t val, uint8_t mode) {
    _send_nibble(val & 0xF0, mode);
    _send_nibble((val << 4) & 0xF0, mode);
}

void LCD::_send_nibble(uint8_t nibble, uint8_t mode) {
    uint8_t v = (nibble & 0xF0) | mode | _BACKLIGHT;
    _write_byte(v);
    sleep_us(1);
    _write_byte(v | _ENABLE);
    sleep_us(1);
    _write_byte(v);
    sleep_us(50);
}

void LCD::_write_byte(uint8_t val) {
    if (!_lcd_ok) return;               // already failed: skip until lcd_start() retries
    if (i2c_write_timeout_us(i2c0, _LCD_ADDR, &val, 1, false, _I2C_TIMEOUT_US) != 1)
        _lcd_ok = false;
}