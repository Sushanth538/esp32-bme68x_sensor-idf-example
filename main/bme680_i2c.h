#ifndef BME680_I2C_H
#define BME680_I2C_H

#include <stdint.h>
#include "driver/i2c.h"
#include "bme68x_defs.h"

#define BME680_I2C_NUM I2C_NUM_0

void i2c_master_init(void);

int8_t user_i2c_read(uint8_t reg_addr, uint8_t *data, uint32_t len, void *intf_ptr);
int8_t user_i2c_write(uint8_t reg_addr, const uint8_t *data, uint32_t len, void *intf_ptr);
void user_delay_us(uint32_t period, void *intf_ptr);

#endif
