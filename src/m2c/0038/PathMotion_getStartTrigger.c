#include "common.h"
#include "m2c_macros.h"

/* Name of the object whose trigger starts the trip. */
s128 *PathMotion_getStartTrigger(s128 *arg0, void **arg1) {
    void *temp_t6;

    temp_t6 = *arg1;
    M2C_FIELD(arg0, s128 *, 0) = M2C_FIELD(temp_t6, s128 *, 0xF0);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x100);
    return arg0;
}
