#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "lcd.h"


// I2C defines
// This example will use I2C1 on GPIO0 (SDA) and GPIO1 (SCL) running at 100KHz.
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define I2C_PORT i2c0
#define I2C_SDA 0
#define I2C_SCL 1
#define VBUS_PIN 40
#define GND_PIN 38
#define LED_PIN 15

LCD lcd;


void show_motion_sensor_status(bool motion_detected) {
    char line[17];
    if (motion_detected) {
        lcd.line(0, "Motion detected!");
    } else {
        lcd.line(0, "No motion");
    }
    snprintf(line, sizeof(line), "Raw value: %d", gpio_get(28));
    lcd.line(1, line);
}


int main()
{

    const uint MOTION_SENSOR_PIN = 28;
    stdio_init_all();

    // I2C Initialisation. Using it at 100Khz.
    i2c_init(I2C_PORT, 100*1000);
    
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);
    lcd.init();  // after the I2C block and pins are set up
    // For more examples of I2C use see https://github.com/raspberrypi/pico-examples/tree/master/i2c
    gpio_init(MOTION_SENSOR_PIN);
    gpio_set_dir(MOTION_SENSOR_PIN, GPIO_IN);
    gpio_pull_down(MOTION_SENSOR_PIN);
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    bool prev_value = false, curr_value = false;

    while (true) {
        if (!lcd.check_lcd_ok()) {
            lcd.init();
            printf(lcd.check_lcd_ok() ? "LCD: reconnected\n"
                          : "LCD: no response at 0x%02X (check wiring/address)\n", lcd.check_lcd_addr());
        }
        curr_value = gpio_get(MOTION_SENSOR_PIN);
        if ( (prev_value == false && curr_value == true) ) { // rising edge detected
            printf("Motion sensor value changed from %d to %d\n", prev_value, curr_value);
            show_motion_sensor_status(true); 
            gpio_put(LED_PIN, 1); // Turn on the LED when motion is detected   
        }
        else if ( (prev_value == true && curr_value == false) ) { // falling edge detected
            printf("Motion sensor value changed from %d to %d\n", prev_value, curr_value);
            show_motion_sensor_status(false);    
            gpio_put(LED_PIN, 0); // Turn off the LED when no motion is detected
        }
        prev_value = curr_value;
        sleep_ms(5);
    }
}
