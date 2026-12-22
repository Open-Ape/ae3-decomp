#include "common.h"

typedef struct {
    f32 x, y, z;
    u32 w;
} Vtx16;

extern u8 D_0062F028;
extern s32 D_0062F020;
extern s32 D_0062F024;

s32 func_003B2AE0(s32, s32, s32, s32, f32 *, f32 *, s32);

void * func_00103328(s32 arg0, s32 arg1, u16 *idx, Vtx16 *vtx, s32 arg4) {
    f32 v[4][4];
    f32 col[4];
    u32 w;
    u32 hi;
    u32 lo;
    s32 i;

    w = vtx[idx[0]].w;
    lo = w & 0xFF;
    hi = (w >> 8) & 0xFFFF;
    if (D_0062F028 == 0 ? (lo & (1 << D_0062F020)) != 0 : hi == D_0062F024) {
        col[1] = 0.0f;
        col[2] = 0.0f;
        col[0] = 1.0f;
        col[3] = 1.0f;
    } else {
        col[0] = col[1] = col[2] = col[3] = 1.0f;
    }
    for (i = 0; i < 4; i++) {
        v[i][3] = 1.0f;
        v[i][0] = vtx[idx[i % 3]].x;
        v[i][1] = vtx[idx[i % 3]].y;
        v[i][2] = vtx[idx[i % 3]].z;
    }
    return func_003B2AE0(arg0, arg1, arg4, 4, col, &v[0][0], 0);
}
