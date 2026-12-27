/* matching device: enable VU0 for the position difference. */
#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: combine the updated low half with the original high half. */
static inline s128 SetY(s128 p, f32 y)
{
    s128 lo;
    /* matching device: replace Y and retain the X lane of p. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(p));
    Pair hi = __builtin_mips5900_pcpyud((Pair)p, (Pair)p);
    return (s128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

typedef float Vec __attribute__((vector_size(16)));
extern void *playerSettings;

/* matching device: keep the adjusted position in vector form for the subtraction. */
static inline Vec Offset(void *self)
{
    s128 pos = SetY(M2C_FIELD(self, s128 *, 0x20), M2C_FIELD(self, f32 *, 0x5C));
    Vec origin = M2C_FIELD(self, Vec *, 0x860);
    return __builtin_mips5900_vsub(15, (Vec)pos, origin, (Vec)pos);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a numeric conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"((s128)v));
    return x;
}

s32 PlayerBody_canJumpAgain(void *self)
{
    Vec d = Offset(self);
    f32 y = GetX((Vec)__builtin_mips5900_prot3w((Words)d));
    f32 speed = M2C_FIELD(self, f32 *, 0x24C);
    f32 high = M2C_FIELD(playerSettings, f32 *, 0x50);
    f32 low = M2C_FIELD(playerSettings, f32 *, 0x54);
    /* matching device: keep zero in f4 for the two direction tests. */
    register f32 zero asm("$f4") = 0.0f;
    s32 result = 0;
    s32 forward = 1;
    if (!(speed >= zero))
        forward = 0;

    if ((u8)forward && high <= y)
        goto success;
    u8 next = 1;
    if (!(speed >= zero))
        next = 0;

    s32 inverse = next ^ 1;
    if (inverse && low <= y) {
success:
        result = 1;
    }
    return result;
}
