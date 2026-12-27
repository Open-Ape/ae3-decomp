#include "common.h"
#include "m2c_macros.h"

/* Marks the time of the motion as not started; the step of this order does not read it. */
void OrderAnimRollerPlay_start(void *arg0) {
    M2C_FIELD(arg0, f32 *, 0x9c) = -1.0f;
}
