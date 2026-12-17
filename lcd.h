#pragma once
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include <cstdint>

class LCD {
public:
   
    void set_cursor(uint8_t col, uint8_t row);  
    void init();
    void line(int row, const char *str);
    void print(const char *str);

    bool check_lcd_ok() const { return _lcd_ok; }
    uint8_t check_lcd_addr() const { return _LCD_ADDR; }

   



private:
    i2c_inst_t *i2c;
    uint8_t address;
    bool _lcd_ok = false;

    // ---------- LCD driver ----------
    static constexpr uint8_t _RS        = 0x01;
    static constexpr uint8_t _ENABLE    = 0x04;
    static constexpr uint8_t _BACKLIGHT = 0x08;
    
    
    static constexpr uint _I2C_BAUD       = 100 * 1000;
    static constexpr uint _I2C_TIMEOUT_US = 2000;  // one write normally takes about 200 us

    static constexpr uint8_t _LCD_ADDR = 0x27;     // use the address your scanner found

    void _cmd(uint8_t data);
    void _write_char(char c);
    void _send(uint8_t data, uint8_t mode);
    void _send_nibble(uint8_t nibble, uint8_t mode);
    void _write_byte(uint8_t data);
};