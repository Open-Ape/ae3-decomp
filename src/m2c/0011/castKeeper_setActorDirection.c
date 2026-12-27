#include "common.h"
#include "m2c_macros.h"

void Puppet_setDirection(s32, s128);

/* Lets an actor look in a direction. */
void castKeeper_setActorDirection(s32 arg0, s32 arg1, s128 arg2) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(((arg1 * 0x10) + arg0), s32 *, 0xC);
    if (temp_t7 != 0) {
        Puppet_setDirection(temp_t7, arg2);
    }
}
