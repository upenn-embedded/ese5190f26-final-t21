#ifndef CAR_H
#define CAR_H

#include "i2c.h"

i2c_status_t Car_init(void);
i2c_status_t Car_setSteering(float value);
i2c_status_t Car_setThrottle(float value);
i2c_status_t Car_stop(void);

#endif