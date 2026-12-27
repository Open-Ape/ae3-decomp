#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

typedef struct {
    v4sf q0;
    v4sf q10;
    u8 f20;
    u8 pad21[3];
    s32 f24;
    s32 f28;
    s32 f2C;
    u8 f30[0x70];
    u8 fA0[0x70];
    v4sf q110;
    s32 f120;
    s32 f124;
} Obj;

void Timer_set(void *, f32);
void EntityTransform_construct(void *);

/* Sets up a segment of a rope at rest, with its rope and its number. */
void RopeEntitySegment_construct(Obj *p, s32 a1, s32 a2)
{
    Timer_set(&p->f24, 0.0f);
    Timer_set(&p->f28, 0.0f);
    p->f2C = a1;
    EntityTransform_construct(p->f30);
    EntityTransform_construct(p->fA0);
    p->f124 = a2;
    p->f120 = 0;
    p->q110 = vz;
    p->q10 = vz;
    p->q0 = vz;
    p->f20 = 0;
}
