/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for this schedule. */
#include "common.h"
#include "m2c_macros.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
extern void *EffectHandle_placement(u16 *);

/* Matches the effects to the player's size and visibility before drawing, with an extra scale factor for the energy
 * light. */
void PlayerEffects_scaleEffects(u8 *self)
{
    s128 value = 0;
    void *owner = *(void **)self;
    if (M2C_FIELD(owner, u8 *, 0x477)) {
        s128 v = M2C_FIELD(owner, s128 *, 0x1B0);
        s32 y = M2C_FIELD(owner, s32 *, 0x1EC);
        s128 low;
        /* matching device: interleave the packed source with the replacement height. */
        asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
        v2di high = __builtin_mips5900_pcpyud((v2di)v, (v2di)v);
        value = (s128)__builtin_mips5900_pcpyld(high, (v2di)low);
    }
    M2C_FIELD(EffectHandle_placement((u16 *)(self + 4)), s128 *, 0x40) = value;
    M2C_FIELD(EffectHandle_placement((u16 *)(self + 8)), s128 *, 0x40) = value;
    void *last = EffectHandle_placement((u16 *)(self + 12));
    /* matching device: transfer the scale from s0 to the X lane after the last lookup. */
    register f32 scale asm("s0") = M2C_FIELD(self, f32 *, 0x10);
    v4sf v = (v4sf)value;
    v4sf s = __builtin_mips5900_vpromotef(scale);
    v4sf prod = __builtin_mips5900_vmulbc(15, v, s, 1, s);
    M2C_FIELD(last, v4sf *, 0x40) = prod;
}
