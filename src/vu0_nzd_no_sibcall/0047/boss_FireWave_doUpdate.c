/* matching device: -Os -G0 -mvu0-use-vf1-vf31 -mno-check-zero-division -fno-optimize-sibling-calls for scheduling and allocation. */
#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));
f32 func_001044B8(void *, s32);
void func_0010CD14(void **);
void func_0010D080(void *, Vec);
void Entity_kill(void *);
float func_004748AC(Vec, Vec);

static inline f32 root(f32 x)
{
    f32 result;
    /* matching device: preserve the two delay instructions before the EE square root. */
    __asm__ volatile("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(result) : "f"(x));
    return result;
}

void boss_FireWave_doUpdate(u8 *self)
{
    void **target = (void **)(self + 0x160);
    Vec pos;
    Vec delta = M2C_FIELD(self, Vec *, 0x100);
    delta = __builtin_mips5900_vmulf(15, delta, M2C_FIELD(self, f32 *, 0x140), delta);
    delta = __builtin_mips5900_vmulf(15, delta, M2C_FIELD(self, f32 *, 0x120), delta);
    pos = M2C_FIELD(self, Vec *, 0xF0);
    pos = __builtin_mips5900_vadd(15, pos, delta, pos);
    M2C_FIELD(self, Vec *, 0xF0) = pos;
    ++M2C_FIELD(self, s32 *, 0x148);
    func_0010D080(target, pos);
    if (M2C_FIELD(self, s32 *, 0x148) % M2C_FIELD(self, s32 *, 0x14C) == 0)
        func_0010CD14(target);
    if (func_001044B8(self, 1) >= 10.0f)
        Entity_kill(self);
    s128 end = M2C_FIELD(self, s128 *, 0xF0);
    if (root(func_004748AC((Vec)end, (Vec)end)) >= 100.0f)
        Entity_kill(self);
}
