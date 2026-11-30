#ifndef DRIVER_CORE_H
#define DRIVER_CORE_H

#ifdef __cplusplus
extern "C" {
#endif

void drv_gpio_set(int pin);
void drv_gpio_clear(int pin);
int drv_gpio_read(int pin);
void drv_spi_send_byte(int data);
void drv_i2c_start(void);
void drv_i2c_stop(void);
void drv_i2c_write_byte(int data);

#ifdef __cplusplus
}
#endif

#endif