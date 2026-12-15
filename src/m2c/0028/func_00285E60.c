#include "common.h"

typedef struct {
    u128 r[4];
} Mat285;

typedef struct {
    s32 f0;
    f32 f4;
    s32 pad8[2];
    f32 f10;
    s32 pad14[11];
    Mat285 m;
    s32 f80;
} Ent285;

extern s32 D_0064AE10;
Ent285 *func_00285D80(void);

void func_00285E60(Mat285 *src, f32 a, f32 b)
{
    Mat285 m = *src;
    Ent285 *e = func_00285D80();

    e->f4 = a;
    e->f10 = b;
    e->f80 = D_0064AE10;
    e->m = m;
    e->f0 = 1;
}
