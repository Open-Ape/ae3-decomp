#include "common.h"

typedef struct Obj {
    s32 state;
    u8 pad4[0x9C];
    u64 mask;
} Obj;

extern s32 D_00746EF0[];
extern s32 Sg2StreamVoice_stop(u64);

s32 Sg2ExSt_stop(Obj *o)
{
    u64 i;
    u64 mask = o->mask;
    s32 state;

    s32 *flag = D_00746EF0;

    for (i = 0; i < 48; i++, flag++) {
        if (mask & (1ULL << (s32)i))
            *flag = 1;
    }
    state = o->state;
    o->state = 0;
    if (state >= 16) {
        /* matching device: reload the 64-bit argument after restoring ra. */
        u64 value;
        asm("ld %0,%1" : "=r"(value) : "m"(o->mask));
        return Sg2StreamVoice_stop(value);
    }

    /* matching device: materialize the failure result before the return address reload. */
    register s32 result asm("v0") = -1;
    asm volatile("" : : "r"(result) : "ra");
    return result;
}
