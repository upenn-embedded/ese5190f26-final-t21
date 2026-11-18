#ifndef PAJ7620U2_H
#define PAJ7620U2_H

#include <stdbool.h>
#include <stdint.h>

#define PAJ7620U2_ADDRESS 0x73u

/* Gesture codes from DFRobot's fast-mode interface. */
#define PAJ_GESTURE_NONE          0x0000u
#define PAJ_GESTURE_RIGHT         0x0001u
#define PAJ_GESTURE_LEFT          0x0002u
#define PAJ_GESTURE_UP            0x0004u
#define PAJ_GESTURE_DOWN          0x0008u
#define PAJ_GESTURE_FORWARD       0x0010u
#define PAJ_GESTURE_BACKWARD      0x0020u
#define PAJ_GESTURE_CLOCKWISE     0x0040u
#define PAJ_GESTURE_ANTICLOCKWISE 0x0080u
#define PAJ_GESTURE_WAVE          0x0100u

/* 0=success, 1=no ACK, 2=ID read mismatch, 3=table write failure. */
uint8_t paj7620u2_init(void);
uint16_t paj7620u2_failed_step(void);
bool paj7620u2_read_id(uint8_t *low, uint8_t *high);
/* true indicates I2C worked; gesture=0 means nothing detected. */
bool paj7620u2_get_gesture(uint16_t *gesture);
const char *paj7620u2_gesture_name(uint16_t gesture);

#endif /* PAJ7620U2_H */
