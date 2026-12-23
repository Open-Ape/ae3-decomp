#include "common.h"

typedef struct {
    u32 mt[624];
    s32 mti;
} MTState;

extern s32 func_0036F2DC(MTState *s);

u32 func_0036F444(MTState *s)
{
    u32 y = s->mt[s->mti];
    func_0036F2DC(s);
    y ^= y >> 11;
    y ^= (y << 7) & 0x9D2C5680;
    y ^= (y << 15) & 0xEFC60000;
    y ^= y >> 18;
    return y;
}
