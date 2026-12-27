#include "common.h"
#include "m2c_macros.h"

/* Returns the name of the sound effect that is playing. */
void *SoundEffect_getName(void *arg0, void ****arg1) {
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0x40);
    return arg0;
}
