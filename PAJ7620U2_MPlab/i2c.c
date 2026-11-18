/* ESE 5190: ATmega328PB hardware TWI0 (100 kHz) driver.
 * Deliberately use literal bit masks to avoid XC8 TWEN0/TWEN ambiguity.
 */
#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <stdint.h>
#include <stdbool.h>
#include "i2c.h"

#define I2C_CLOCK_HZ 100000UL
#define I2C_TIMEOUT  60000u

/* TWCR0 bits: TWINT=7, TWSTA=5, TWSTO=4, TWEN=2. */
#define CTRL_INT   0x80u
#define CTRL_START 0x20u
#define CTRL_STOP  0x10u
#define CTRL_EN    0x04u

static bool twi_wait(void)
{
    uint16_t ticks = I2C_TIMEOUT;
    while ((TWCR0 & CTRL_INT) == 0u) {
        if (--ticks == 0u) {
            return false;
        }
    }
    return true;
}

static uint8_t twi_state(void)
{
    return (uint8_t)(TWSR0 & 0xF8u);
}

static void twi_stop(void)
{
    TWCR0 = CTRL_INT | CTRL_EN | CTRL_STOP;
}

static bool twi_start(void)
{
    uint8_t status;
    TWCR0 = CTRL_INT | CTRL_EN | CTRL_START;
    if (!twi_wait()) {
        return false;
    }
    status = twi_state();
    return status == 0x08u || status == 0x10u;
}

static bool twi_send(uint8_t data, uint8_t expected_state)
{
    TWDR0 = data;
    TWCR0 = CTRL_INT | CTRL_EN;
    if (!twi_wait()) {
        return false;
    }
    return twi_state() == expected_state;
}

static bool twi_receive_last(uint8_t *data)
{
    /* Read one byte, then NACK (master is finished reading). */
    TWCR0 = CTRL_INT | CTRL_EN;
    if (!twi_wait() || twi_state() != 0x58u) {
        return false;
    }
    *data = TWDR0;
    return true;
}

void i2c_init(void)
{
    /* The MCU runs at 5 V by default. DO NOT enable its pullups to 5 V.
       Use safe external 3.3 V pullups and appropriate bidirectional
       level shifting for a non-5-V-tolerant sensor module. */
    DDRC &= (uint8_t)~((1u << 4) | (1u << 5));
    PORTC &= (uint8_t)~((1u << 4) | (1u << 5));

    TWSR0 = 0u;  /* Prescaler = 1 */
    TWBR0 = (uint8_t)((F_CPU / I2C_CLOCK_HZ - 16UL) / 2UL);
    TWCR0 = CTRL_EN;
}

bool i2c_probe(uint8_t address7)
{
    bool ok;
    ok = twi_start() && twi_send((uint8_t)(address7 << 1), 0x18u);
    twi_stop();
    return ok;
}

bool i2c_write_register(uint8_t address7, uint8_t reg, uint8_t value)
{
    bool ok;
    ok = twi_start() &&
         twi_send((uint8_t)(address7 << 1), 0x18u) &&
         twi_send(reg, 0x28u) &&
         twi_send(value, 0x28u);
    twi_stop();
    return ok;
}

bool i2c_read_register(uint8_t address7, uint8_t reg, uint8_t *value)
{
    bool ok;
    if (value == 0) {
        return false;
    }
    ok = twi_start() &&
         twi_send((uint8_t)(address7 << 1), 0x18u) &&
         twi_send(reg, 0x28u) &&
         twi_start() &&
         twi_send((uint8_t)((address7 << 1) | 1u), 0x40u) &&
         twi_receive_last(value);
    twi_stop();
    return ok;
}
