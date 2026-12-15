#include "common.h"

typedef struct {
    s32 p0;
    f32 f4;
    s32 p8;
    s32 pC;
    u128 q10;
    u128 q20;
    u128 q30;
    u8 m40[0x40];
    s32 mode;
} S_1096C4;

extern void func_0028572C(s32, u128, void *, u128, s32, s32);
extern void func_00285774(s32, u128, f32, s32, s32);
extern void func_002857AC(s32, u128, f32, u128, s32, s32);

void func_001096C4(S_1096C4 *s)
{
    switch (s->mode) {
    case 0:
        func_0028572C(s->p0, s->q10, s->m40, s->q30, s->p8, s->pC);
        break;
    case 1:
        func_00285774(s->p0, s->q10, s->f4, s->p8, s->pC);
        break;
    case 2:
        func_002857AC(s->p0, s->q10, s->f4, s->q20, s->p8, s->pC);
        break;
    }
}
