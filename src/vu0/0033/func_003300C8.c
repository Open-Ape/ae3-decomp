/* matching device: folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

typedef int Lanes __attribute__((vector_size(16)));

static inline Lanes Pair(f32 x, f32 y)
{
    Lanes p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Lanes zw = Pair(z, w);
    Lanes xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

s32 func_00350988(void);

u128 func_003300C8(u8 *self, s32 index)
{
    if (func_00350988() == 3) {
        u8 *owner = FIELD(u8 *, self, 4);
        u8 *model = FIELD(u8 *, owner, 64);
        u8 **p = (u8 **)(FIELD(u8 *, model, 4) + 60);
        s32 i;
        for (i = 0; i < 2; i++) {
            u8 *item = *p++;
            if (item) {
                if (index != 0) {
                    --index;
                    continue;
                }
                Vec pos = (Vec)SetY(FIELD(u128, item, 112), FIELD(f32, item, 172));
                Vec offset = (Vec)Pack(0, 10, 0, 0);
                return (u128)__builtin_mips5900_vadd(15, pos, offset, pos);
            }
        }
    }
    return (u128)0;
}
