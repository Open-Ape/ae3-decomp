#include "common.h"
#include "m2c_macros.h"

void Puppet_setTint(void *, s128, f32);

/* Gives the model of an actor a color with a certain share; nothing calls it. */
void castKeeper_setActorTint(s32 arg0, s32 arg1, s128 arg2, f32 argf0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(((arg1 * 0x10) + arg0), s32 *, 0xC);
    if (temp_t7 != 0) {
        Puppet_setTint(temp_t7, arg2, argf0);
    }
}
