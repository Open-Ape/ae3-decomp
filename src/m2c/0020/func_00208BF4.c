#include "common.h"
#include "m2c_macros.h"

extern s32 D_006ADA88;
void *func_0041B800(s32);

typedef struct {
    void *vt;
    s8 b4;
    s32 x8;
    s8 bC;
    s32 x10;
    s32 x14;
} S;

void *func_00208BF4(s32 arg0) {
    S *p = func_0041B800(0x20);
    p->x8 = arg0;
    p->b4 = 0;
    p->bC = 0;
    p->vt = &D_006ADA88;
    p->x14 = 0;
    return p;
}
