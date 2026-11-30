#include "../inc/DriverCore.h"
#include "../inc/asm_drivers.h"

void drv_gpio_set(int pin) { 
    gpio_set_fast(pin); 
}

void drv_gpio_clear(int pin) { 
    gpio_clear_fast(pin); 
}

int drv_gpio_read(int pin) { 
    return gpio_read_fast(pin); 
}

void drv_spi_send_byte(int data) { 
    spi_send_byte_fast(data); 
}

void drv_i2c_start(void) { 
    i2c_start_fast(); 
}

void drv_i2c_stop(void) { 
    i2c_stop_fast(); 
}

void drv_i2c_write_byte(int data) { 
    i2c_write_byte_fast(data); 
}