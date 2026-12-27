#include "common.h"
#include "m2c_macros.h"

M2C_UNK MotionPart_construct();
M2C_UNK playerMotion_find();

s32 playerMotion_makeWhole(s32 arg0, s32 arg1) {
    u8 sp[0x10];
    MotionPart_construct(arg0 + 0x20);
    MotionPart_construct(sp);
    playerMotion_find(arg0, arg1, sp);
    return arg0;
}
