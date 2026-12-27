#include "common.h"
#include "m2c_macros.h"

M2C_UNK MotionPart_construct();
s32 playerMotion_find(s32, s32, void *);

s32 playerMotion_findWhole(s32 arg0, s32 arg1) {
    u8 sp[0x10];
    MotionPart_construct(sp);
    return playerMotion_find(arg0, arg1, sp);
}
