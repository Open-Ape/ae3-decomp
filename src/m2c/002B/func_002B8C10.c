#include "common.h"
#include "m2c_macros.h"
void func_002ABCA0(s32, f32, f32);
void func_002B8354(s32, f32, f32);
f32 func_0038BEC8(M2C_UNK *, f32, f32, f32);
void func_0038DBF8(s32, f32, u8);
M2C_UNK func_0053D5E4();
void func_0053D8BC();
void func_0053D950(s32, f32);
extern M2C_UNK D_006926F0;
extern s32 *D_006926F8;
extern s32 D_006926FC;
extern s32 D_006A3318;
extern s32 D_006A331C;
extern s8 D_0073FF24;
extern f32 D_0074068C;

void func_002B8C10(void) {
    M2C_UNK *state = &D_006926F0;
    f32 alpha;
    f32 step;

    if (M2C_FIELD(state, u8 *, 4) == 0) {
        D_0074068C = 1.0f;
        M2C_FIELD(state, u8 *, 4) = 1U;
    }
    step = 0.08f;
    func_0053D950(D_006926FC, D_0074068C);
    func_0053D8BC(D_006926FC, 0);
    func_0053D5E4(D_006926F8);
    func_0038DBF8(*D_006926F8, D_0074068C, 0);
    alpha = func_0038BEC8(&D_006926F0, D_0074068C, step, 0.0f);
    D_0074068C = alpha;
    if (alpha <= 0.0f) {
        func_002ABCA0(D_006A3318, 1.0f, step);
        func_002B8354(D_006A331C, 1.0f, step);
        D_0073FF24 = 1;
    }
}
