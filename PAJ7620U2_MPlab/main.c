/* ESE 5190: PAJ7620U2 sensor test, ATmega328PB Xplained Mini, MPLAB XC8.
 * UART0 is mapped to the on-board mEDBG Virtual COM Port.
 * No Arduino libraries are needed.
 */
#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <stdint.h>
#include <stdio.h>
#include <util/delay.h>
#include "uart.h"
#include "i2c.h"
#include "paj7620u2.h"

int main(void)
{
    uint8_t status;
    uint8_t id_low;
    uint8_t id_high;
    uint16_t gesture;

    uart_init();
    i2c_init();
    _delay_ms(500);  /* Allow time for terminal/DTR to connect. */

    printf("\r\n=== ESE5190 PAJ7620U2 GESTURE TEST ===\r\n");
    printf("ATmega328PB / USART0 9600 / TWI0 100kHz / I2C 0x73\r\n");

    status = paj7620u2_init();
    if (status != 0u) {
        printf("INIT FAILED, code=%u, step=%u\r\n",
               (unsigned)status, (unsigned)paj7620u2_failed_step());
        if (status == 1u) {
            printf("No I2C ACK at 0x73: check wires and level shifter.\r\n");
        } else if (status == 2u) {
            printf("Sensor ID mismatch or I2C read failed.\r\n");
        } else {
            printf("Configuration I2C write/read failed.\r\n");
        }
        while (1) {
            _delay_ms(1000);
        }
    }

    id_low = 0u;
    id_high = 0u;
    if (paj7620u2_read_id(&id_low, &id_high)) {
        printf("Sensor ID: 0x%02X 0x%02X\r\n",
               (unsigned)id_low, (unsigned)id_high);
    }
    printf("INIT OK. Move your hand over the sensor.\r\n");

    while (1) {
        gesture = PAJ_GESTURE_NONE;
        if (!paj7620u2_get_gesture(&gesture)) {
            printf("I2C READ ERROR\r\n");
            _delay_ms(300);
            continue;
        }
        if (gesture != PAJ_GESTURE_NONE) {
            printf("Gesture: %s (0x%03X)\r\n",
                   paj7620u2_gesture_name(gesture), (unsigned)gesture);
            /* Let a wave event settle, as in the Arduino fast-mode library. */
            if (gesture == PAJ_GESTURE_WAVE) {
                _delay_ms(500);
            } else if (gesture == PAJ_GESTURE_FORWARD ||
                       gesture == PAJ_GESTURE_BACKWARD) {
                _delay_ms(200);
            }
        }
        _delay_ms(40);
    }
}
