#include "common.h"

extern void *func_00239CC8(void *, void *, void *, void *, void *);
extern void *func_00239DAC(void *, void *, void *, void *, void *);

s32 func_00239A80(void ***owner, void *a, void *b, void *first, s32 count) {
    void *object = **owner;
    s32 result = 0;
    if (object) result = (s32)(func_00239CC8(object, a, b, first, first + count*4) - first) >> 2;
    return result;
}

s32 func_00239ACC(void ***owner, void *a, void *b, void *first, s32 count) {
    void *object = **owner;
    s32 result = 0;
    if (object) result = (s32)(func_00239DAC(object, a, b, first, first + count*4) - first) >> 2;
    return result;
}
