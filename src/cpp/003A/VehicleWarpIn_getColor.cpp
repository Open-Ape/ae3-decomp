#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* Layout inferred from the float comparison and the byte test at offset 4. */
struct Timer {
    f32 t;
    bool on;
};

/* Gives the white glow of an appearing vehicle, which fades in the second half of the first second; returns 0 when it
 * is over. */
extern "C" s32 VehicleWarpIn_getColor(Timer *timer, v4si *color, f32 *alpha)
{
    if (!timer->on || 1.0f < timer->t)
        return 0;

    f32 remaining = 1.0f - timer->t;
    v4si white;
    f32 zero;
    /* matching device: pack two copies of the same float from the scalar register. */
    __asm__("ppacw %0,%1,%2" : "=r"(white) : "r"(1.0f), "r"(1.0f));
    /* matching device: load the clamp bound immediately before packing all four lanes. */
    __asm__("mtc1 $0,%0\n\tppacw %1,%1,%1" : "=f"(zero), "+r"(white));
    *color = white;
    *alpha = ((remaining + remaining) >? zero) <? 1.0f;
    return 1;
}
