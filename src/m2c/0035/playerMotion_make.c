#include "common.h"
#include "m2c_macros.h"

M2C_UNK MotionPart_construct(void *);
M2C_UNK playerMotion_find(s32, s32, void *);

s32 playerMotion_make(s32 arg0, s32 arg1, void *arg2) {
    MotionPart_construct(arg0 + 0x20);
    playerMotion_find(arg0, arg1, arg2);
    return arg0;
}
