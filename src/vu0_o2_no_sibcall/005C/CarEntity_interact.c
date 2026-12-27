/* matching device: -O2 -fno-optimize-sibling-calls for instruction scheduling */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

s32 CarEntity_findGround(void *, u128);
void CarEntity_touchNearby(void *);

typedef struct { v4sf r[4]; } M;

typedef struct {
    u8 pad[0x148];
    u8 active;
    u8 pad149[0x207];
    u8 flag;
    u8 pad351[0xF];
    M m;
} CarEntity;

void CarEntity_interact(CarEntity *self)
{
    if (self->active) {
        /* matching device: use the four VU matrix registers and the implicit accumulator. */
        register v4sf a asm("vf2") = self->m.r[0];
        /* matching device: keep the preceding matrix row live before the next load */
        __asm__ volatile("" : : "j"(a) : "memory");
        register v4sf b asm("vf3") = self->m.r[1];
        register v4sf c asm("vf4") = self->m.r[2];
        register v4sf r asm("vf1");
        /* matching device: start the VU accumulator before fetching the fourth row */
        asm volatile("vmulax.xyzw ACC,%0,vf0x" : : "j"(a), "j"(b), "j"(c) : "memory");
        register v4sf d asm("vf5") = self->m.r[3];
        /* matching device: complete the VU accumulator chain with W */
        asm volatile("vmadday.xyzw ACC,%1,vf0y\n\t"
            "vmaddaz.xyzw ACC,%2,vf0z\n\t"
            "vmaddw.xyzw %0,%3,vf0w"
            : "=j"(r) : "j"(b), "j"(c), "j"(d));
        self->flag = CarEntity_findGround(self, (u128)r);
        CarEntity_touchNearby(self);
    }
}
