/* matching device: folder uses -Os -G0 -mvu0-use-vf1-vf31 -fno-optimize-sibling-calls for the retail instruction sequence. */
#include "common.h"
#include "m2c_macros.h"

typedef int Words __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));
typedef long Double __attribute__((mode(V2DI)));

static inline u128 SetY(u128 value, f32 y)
{
    Words low;
    /* matching device: insert the new Y lane while retaining X. */
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(value));
    Double hi = __builtin_mips5900_pcpyud((Double)value, (Double)value);
    return (u128)__builtin_mips5900_pcpyld(hi, (Double)low);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline f32 Length(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 x;
    /* matching device: extract the low word without converting the bits. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(d));
    return __builtin_sqrtf(x);
}

s32 PlayerBody_playsIdleMotion(void *);
void PlayerEffects_updateEnergy(void *);

/* Eases the energy light toward full size while idle and half size otherwise, refreshing the energy effects after
 * moves over 50 units in one frame. */
void PlayerEffects_updateEnergyLight(void *self)
{
    void *owner = *(void **)self;
    f32 goal = PlayerBody_playsIdleMotion(owner) ? 1.0f : 0.5f;
    f32 *value = &M2C_FIELD(self, f32 *, 0x10);
    *value += (goal - *value) * 0.07f;

    Vec origin = (Vec)M2C_FIELD(owner, u128 *, 0x7B0);
    Vec pos = (Vec)SetY(M2C_FIELD(owner, u128 *, 0x20), M2C_FIELD(owner, f32 *, 0x5C));
    if (Length(Sub(pos, origin)) > 50.0f) {
        M2C_FIELD(self, s32 *, 0x14) = 0;
        PlayerEffects_updateEnergy(self);
    }
}
