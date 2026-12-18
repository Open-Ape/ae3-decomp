/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the EE instruction schedule. */
#include "common.h"
#include "m2c_ee_packed.h"
typedef float Vec __attribute__((vector_size(16)));

void func_003560F4(void *, const void *);

static inline s128 position(u8 *self)
{
    s128 v = *(s128 *)(self + 0x20);
    s128 lo;
    /* matching device: insert the scalar Y coordinate. */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(*(f32 *)(self + 0x5C)), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

void func_003503A0(u8 *self, const void *matrix, s32 mode)
{
    if (mode < 0)
        mode = 0;
    if (mode != 3 || *(f32 *)(self + 0x24C) == 0.0f) {
        s128 before = position(self);
        func_003560F4(self + 0x10, matrix);
        s128 after = position(self);
        Vec offset = *(Vec *)(self + 0x780);
        Vec diff = __builtin_mips5900_vsub(15, (Vec)after, (Vec)before, (Vec)after);
        self[0x47F] = 1;
        *(Vec *)(self + 0x780) = __builtin_mips5900_vadd(15, offset, diff, offset);
    }
}
