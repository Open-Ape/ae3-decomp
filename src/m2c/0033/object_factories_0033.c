#include "common.h"

void *_Znwj(u32);
void PlayerSwimming_construct(void *, s32, u8, f32);
void PlayerHanging_construct(void *, s32, s128, u8);

/* Creates the swimming state on water entry, after a hit or after a catch, preserving the air supply when the supplied
 * value is negative. */
void *PlayerSwimming_create(s32 arg0, u8 arg1, f32 fp0)
{
    void *entry = _Znwj(0x100);
    PlayerSwimming_construct(entry, arg0, arg1, fp0);
    return entry;
}

void *PlayerHanging_create(s32 arg0, s128 arg1, u8 arg2)
{
    void *entry = _Znwj(0xD0);
    PlayerHanging_construct(entry, arg0, arg1, arg2);
    return entry;
}
