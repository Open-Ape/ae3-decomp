#include "common.h"

extern void *func_00239CC8(void *, s128, s128, void *, void *);
extern void *func_00239DAC(void *, s128, s128, void *, void *, f32);

s32 func_00239A80(void ***owner, s128 a, s128 b, void *first, s32 count) {
    void *object = **owner;
    s32 result = 0;
    if (object) result = (s32)(func_00239CC8(object, a, b, first, first + count*4) - first) >> 2;
    return result;
}

s32 func_00239ACC(void ***owner, s128 a, s128 b, void *first, s32 count, f32 radius) {
    void *object = **owner;
    s32 result = 0;
    if (object) result = (s32)(func_00239DAC(object, a, b, first, first + count*4, radius) - first) >> 2;
    return result;
}
