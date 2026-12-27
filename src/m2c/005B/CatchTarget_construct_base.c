#include "common.h"
#include "m2c_macros.h"

M2C_UNK AimTarget_construct_base(void *, s32, void *, f32);
extern M2C_UNK CatchTarget_vtable;

/* Initializes the player body reference, catch kind and pending status in the base portion of a catch target. */
void CatchTarget_construct_base(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 argf0) {
    AimTarget_construct_base(arg0, arg1, arg2, argf0);
    M2C_FIELD(arg0, s32 *, 0x6C) = arg3;
    M2C_FIELD(arg0, s32 *, 0x70) = arg4;
    M2C_FIELD(arg0, void **, 0) = &CatchTarget_vtable;
    M2C_FIELD(arg0, s32 *, 0x74) = -1;
    M2C_FIELD(arg0, s32 *, 0x78) = 0;
    M2C_FIELD(arg0, s32 *, 0x7C) = 0;
}
