#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "i2c.h"
#include "car.h"

#define PCA9685_ADDR  0x40

#define MODE1         0x00
#define MODE2         0x01
#define PRESCALE      0xFE
#define LED0_ON_L     0x06

#define STEERING_CH   0
#define THROTTLE_CH   1

static i2c_status_t PCA9685_write(uint8_t reg,
                                 uint8_t data)
{
    return i2c_write_register(PCA9685_ADDR,
                              reg, data);
}

static i2c_status_t PCA9685_setPWM(uint8_t channel,
                                  uint16_t count)
{
    uint8_t reg = LED0_ON_L + 4 * channel;

    uint8_t data[5] = {
        reg,
        0x00,
        0x00,
        count & 0xFF,
        (count >> 8) & 0x0F
    };

    i2c_status_t status;

    status = i2c_start(PCA9685_ADDR, I2C_WRITE);

    if (status != I2C_OK)
    {
        i2c_stop();
        return status;
    }

    for (uint8_t i = 0; i < 5; i++)
    {
        status = i2c_write(data[i]);

        if (status != I2C_OK)
            break;
    }

    i2c_stop();

    return status;
}

static float clamp(float value)
{
    if (value > 1.0f)
        return 1.0f;

    if (value < -1.0f)
        return -1.0f;

    return value;
}

static i2c_status_t Car_setPulse(uint8_t channel,
                                float pulse_us)
{
    uint16_t count = (uint16_t)(
        pulse_us * 4096.0f / 20000.0f + 0.5f
    );

    return PCA9685_setPWM(channel, count);
}

i2c_status_t Car_setSteering(float value)
{
    value = clamp(value);

    return Car_setPulse(
        STEERING_CH,
        1500.0f - 500.0f * value
    );
}

i2c_status_t Car_setThrottle(float value)
{
    value = clamp(value);

    return Car_setPulse(
        THROTTLE_CH,
        1500.0f + 500.0f * value
    );
}

i2c_status_t Car_stop(void)
{
    return Car_setThrottle(0.0f);
}

i2c_status_t Car_init(void)
{
    i2c_status_t status;

    i2c_init(F_CPU, 100000UL);

    status = PCA9685_write(MODE1, 0x10);
    if (status != I2C_OK) return status;

    status = PCA9685_write(PRESCALE, 121);
    if (status != I2C_OK) return status;

    status = PCA9685_write(MODE2, 0x04);
    if (status != I2C_OK) return status;

    status = PCA9685_write(MODE1, 0x20);
    if (status != I2C_OK) return status;

    _delay_ms(1);

    status = Car_stop();
    if (status != I2C_OK) return status;

    status = Car_setSteering(0.0f);
    if (status != I2C_OK) return status;

    _delay_ms(2000);

    return I2C_OK;
}