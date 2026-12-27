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
s32 PlayerBody_isInAir(void *);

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
    /* matching device: extract X and leave the return move for the final branch. */
    asm("sll %0,%1,0" : "=r"(x) : "r"((s128)v) : "v0");
    return x;
}

s32 PlayerBody_isBelowTakeOff(void *self)
{
    s32 result = 0;
    if (M2C_FIELD(self, u8 *, 0x911))
        goto success;
    if (PlayerBody_isInAir(self)) {
        u8 forward = 1;
        if (!(M2C_FIELD(self, f32 *, 0x24C) >= 0.0f))
            forward = 0;
        s32 inverse = forward ^ 1;
        if (inverse) {
            Vec d = Offset(self);
            f32 y = GetX((Vec)__builtin_mips5900_prot3w((Words)d));
            if (y < -3.0f) {
success:
                result = 1;
            }
        }
    }
    return result;
}
