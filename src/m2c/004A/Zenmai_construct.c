#include "common.h"

typedef struct {
    s32 f0;
    u8 pad4[0xC];
    u8 m10[0x40];
    u8 m50[0x40];
    s32 f90;
    u8 b94;
    u8 pad95[3];
    s32 f98;
    u8 pad9C[4];
    s32 fA0;
    s32 fA4;
    f32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    u8 bC0;
    u8 padC1[3];
    s32 fC4;
} Obj;

void Matrix_construct(void *);

/* Initializes the windup key's matrices, visibility flags and pulse data when the enemy is constructed. */
void Zenmai_construct(Obj *p)
{
    p->f0 = 0;
    Matrix_construct(p->m10);
    Matrix_construct(p->m50);
    p->fC4 = 0; //M
    p->f90 = 0; //M
    p->fA8 = 1.0f; //M
    p->b94 = 1; //M
    p->f98 = 0; //M
    p->fA0 = 0; //M
    p->fA4 = 0; //M
    p->fAC = 0; //M
    p->fB0 = 0; //M
    p->fB4 = 0; //M
    p->fB8 = 0; //M
    p->fBC = 0; //M
    p->bC0 = 1; //M
}
