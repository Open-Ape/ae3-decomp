#include "common.h"

typedef int Word4 __attribute__((vector_size(16)));
s32 GroundContact_isInWater(void *);
f32 fastCos(f32);

/* matching device: rotate Y into the low word before extraction. */
static inline f32 getY(Word4 x)
{
    f32 y;
    /* matching device: extract the rotated Y lane in a general register. */
    __asm__("sll %0,%1,0" : "=r"(y) : "r"(__builtin_mips5900_prot3w(x)));
    return y;
}

/* Allows swimming while grounded or falling if the submerged ground slopes over 45 degrees or the water depth exceeds
 * nine units minus the margin. */
s32 PlayerBody_shouldSwim(u8 *self, f32 margin)
{
    if (*(s32 *)(self + 0x84C)) {
        s32 valid = 1;
        if (!(*(f32 *)(self + 0x24C) >= 0.0f))
            valid = 0;

        if (valid & 0xff)
            return 0;
    }
    if (GroundContact_isInWater(self + 0x300)) {
        f32 y = getY(*(Word4 *)(self + 0x320));
        f32 h = *(f32 *)(self + 0x344);
        f32 limit = fastCos(0.78539807f);
        s32 inside = 1;
        if (!(y < limit))
            inside = 0;

        if (inside & 0xff)
            return 1;
        if (getY(*(Word4 *)(self + 0x300)) < (h - 9.0f) + margin)
            return 1;
    }
    return 0;
}
