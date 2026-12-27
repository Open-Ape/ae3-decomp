/* matching device: folder disables sibling calls for the final position update. */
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

#define FIELD(type, base, off) (*(type *)((u8 *)(base) + (off)))

u128 Vector_withHeight(u128, f32);
f32 simd_getY(Vec);
typedef struct Body Body;
void PlayerEffects_playAirJump(Body **, f32);

void PlayerBody_bounce(u8 *self, f32 y)
{
    f32 zero = 0.0f;
    FIELD(s32, self, 2124) = 3;
    Vec v = FIELD(Vec, self, 224);
    v = __builtin_mips5900_vmulf(15, v, 12.0f, v);
    u128 pos = SetY((u128)v, y);
    u128 horizontal = Vector_withHeight(pos, zero);
    FIELD(f32, self, 512) = FIELD(f32, self, 516) = zero;
    FIELD(u128, self, 544) = FIELD(u128, self, 560) = FIELD(u128, self, 528) = horizontal;
    f32 height = simd_getY((Vec)pos);
    FIELD(f32, self, 592) = FIELD(f32, self, 596) = FIELD(f32, self, 588) = height;
    FIELD(f32, self, 576) = FIELD(f32, self, 580) = zero;
    PlayerEffects_playAirJump((Body **)(self + 976), 2.0f);
}
