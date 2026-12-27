#include "common.h"
#include "m2c_macros.h"

/* Marks the fall as finished after 4 seconds, so that the next update removes the object. */
void Dropable_VFalling_onInteract(void *arg0)
{
    if (4.0f < M2C_FIELD(arg0, f32 *, 0x84)) {
        M2C_FIELD(arg0, s8 *, 0x50) = 1;
    }
}
