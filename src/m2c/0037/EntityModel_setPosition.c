#include "common.h"
#include "m2c_macros.h"

/* Moves the place of the model to a new position and leaves rotation and size as they are; always true. */
s32 EntityModel_setPosition(void *arg0, s128 arg1) {
    M2C_FIELD(arg0, s128 *, 0x60) = arg1;
    return 1;
}
