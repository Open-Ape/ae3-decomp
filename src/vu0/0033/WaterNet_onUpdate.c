/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the EE instruction schedule. */
#include "common.h"
typedef float Vec __attribute__((vector_size(16)));

Vec randomDirectionInSpace(void);

/* Picks a random offset of 0.1 units each frame and damps both shot values by ten percent when the motion rate reaches
 * one or more. */
void WaterNet_onUpdate(u8 *self)
{
    u8 *p = *(u8 **)(self + 4);
    p = *(u8 **)(p + 4);
    p = *(u8 **)(p + 8);
    p = *(u8 **)(p + 0x148);
    if (*(f32 *)(p + 0x34) >= 1.0f) {
        *(f32 *)(self + 0x80) *= 0.9f;
        *(f32 *)(self + 0x84) *= 0.9f;
    }
    Vec v = randomDirectionInSpace();
    *(Vec *)(self + 0x90) = __builtin_mips5900_vmulf(15, v, 0.1f, v);
}
