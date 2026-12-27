#include "common.h"
#include "m2c_macros.h"

/* Name of the object whose trigger value drives the movement. */
void *PathMotion_getDriver(void *arg0, void **arg1) {
    void *temp_t6;

    temp_t6 = *arg1;
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0xD0);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0xE0);
    return arg0;
}
