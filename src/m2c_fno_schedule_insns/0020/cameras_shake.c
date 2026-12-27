/* matching device: -fno-schedule-insns preserves the conditional store. */
#include "common.h"

typedef struct { u8 pad[0x20]; f32 f20; f32 f24; f32 f28; f32 f2C; f32 f30; f32 f34; } G;
extern G D_00647B30;

/* Starts a vertical shake of the picture: height, number of swings, seconds; a weaker shake does not replace a
 * stronger one. */
void cameras_shake(f32 a, f32 b, f32 c, f32 d) {
    G *g = &D_00647B30;
    if (0.0f < g->f24) {
        f32 value = g->f28, magnitude;
        /* matching device: evaluate the magnitude only for an active fade. */
        __asm__ volatile ("abs.s %0,%1" : "=f"(magnitude) : "f"(a));
        if (__builtin_fabsf(value) > magnitude) {
            return;
        }
    }
    g->f28 = a;
    g->f20 = c;
    g->f30 = b;
    g->f34 = d;
    g->f24 = c;
    g->f2C = a;
}
