#ifndef I2C_H
#define I2C_H

#include <stdbool.h>
#include <stdint.h>

/* ATmega328PB TWI0: PC4=SDA0, PC5=SCL0. 7-bit I2C addresses. */
void i2c_init(void);
bool i2c_probe(uint8_t address7);
bool i2c_write_register(uint8_t address7, uint8_t reg, uint8_t value);
bool i2c_read_register(uint8_t address7, uint8_t reg, uint8_t *value);

#endif /* I2C_H */
