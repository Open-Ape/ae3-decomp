#include "common.h"

typedef struct {
    u128 q0, q10, q20, q30, q40, q50, q60, q70, q80, q90;
    f32 fA0, fA4, fA8;
    u8 fAC;
    f32 fB0;
    u8 padB4[0xC];
    u128 qC0, qD0;
    f32 fE0;
} Obj;

/* Start values of the settings of a barrel, all names empty; the maker of barrels overwrites them. */
void BarrelEntitySettings_construct(Obj *p)
{
    struct { u128 a, b; } unused; /* matching device: dead 32-byte local reproduces retail's empty frame */
    p->fAC = 0;
    p->fA0 = 1.0f;
    p->fB0 = 1.0f;
    p->fE0 = 1.0f;
    p->q10 = 0;
    p->q60 = 0;
    p->fA8 = 10.0f;
    p->q70 = 0;
    p->fA4 = 0.7f;
    p->q40 = 0;
    p->q50 = 0;
    p->q20 = 0;
    p->q30 = 0;
    p->q80 = 0;
    p->q90 = 0;
    p->qC0 = 0;
    p->qD0 = 0;
    p->q0 = 0;
}
