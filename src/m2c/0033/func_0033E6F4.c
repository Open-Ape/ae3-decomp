#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

static inline f32 GetY(s128 v)
{
    f32 y;
    Words r = __builtin_mips5900_prot3w((Words)v);
    /* matching device: take the low word after rotating Y to the front. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(r));
    return y;
}

s32 func_003439A0(void *, s32);
f32 func_00345160(void *);
void *func_00238BF8(u128);

s32 func_0033E6F4(void *self)
{
    s32 active = func_003439A0(self, 10);
    s32 low = func_00345160(self) < 0.9f;
    s32 mode = M2C_FIELD(self, s32 *, 0x84C);
    /* matching device: reuse t5 for the range test and the result after the lookup. */
    register s32 ready asm("t5") = 0;
    if (mode == 2)
        goto check;
    if (mode == 3)
        goto check;
    if (mode == 4)
        goto check;
    if (mode == 13) {
check:
        if (M2C_FIELD(self, f32 *, 0x330) >= 7.5f)
            ready = 1;
    }

    if (active && low && ready) {
        void *p = func_00238BF8(M2C_FIELD(self, u128 *, 0x300));
        ready = 1;
        if (!p)
            return ready;
        s128 pos = SetY(M2C_FIELD(self, s128 *, 0x20), M2C_FIELD(self, f32 *, 0x5C));
        if (GetY(pos) - M2C_FIELD(p, f32 *, 4) >= 6.0f)
            return ready;
    }
    ready = 0;
    return ready;
}
