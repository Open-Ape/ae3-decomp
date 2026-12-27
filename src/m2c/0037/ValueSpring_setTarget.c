#include "common.h"
#include "m2c_macros.h"

/* Sets the value to which the spring pulls. */
void ValueSpring_setTarget(void *arg0, s128 arg1) {
    M2C_FIELD(arg0, s128 *, 0x80) = arg1;
}
