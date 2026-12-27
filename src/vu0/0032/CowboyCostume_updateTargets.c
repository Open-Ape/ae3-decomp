#include "common.h"
#include "m2c_macros.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

u32 AimList_sortPass(s32);
s32 AimList_updateRatings(s32, s128, s128, s32);
s128 simd_Vector_make(f32, f32, f32, f32);
u128 Vector_withHeight(u128, f32);

/* The second vector adds only the vertical offset at +0xD4. */
void CowboyCostume_updateTargets(void *self, s32 target, u8 mode)
{
    /* matching device: load the saved vector before the height offset. */
    s128 saved = M2C_FIELD(self, volatile s128 *, 0xA0);
    f32 offset = M2C_FIELD(self, f32 *, 0xD4);
    void *owner = M2C_FIELD(self, void **, 4);
    /* matching device: order the scalar load before the vector in the call delay slot. */
    f32 height = M2C_FIELD(owner, volatile f32 *, 0x5C);
    s128 position = M2C_FIELD(owner, s128 *, 0x20);
    asm("" : "+r"(position) : "f"(height));

    s128 base = Vector_withHeight(position, height);
    Vec delta = (Vec)simd_Vector_make(0.0f, offset, 0.0f, 0.0f);
    Vec sum = __builtin_mips5900_vadd(15, (Vec)base, delta, (Vec)base);
    AimList_updateRatings(target, (s128)sum, saved, (s32)mode);
    AimList_sortPass(target);
    /* matching device: keep the base vector live across both calls. */
    asm volatile("" : "+r"(base));
}
