#include "common.h"
#include "m2c_macros.h"

/* Sets the speed of the spring per frame. */
void ValueSpring_setVelocity(void *arg0, s128 arg1) {
    M2C_FIELD(arg0, s128 *, 0x70) = arg1;
}
