/* matching device: -fno-builtin preserves the retail instruction order. */
#include "common.h"
#include "m2c_macros.h"

void func_0028419C(void);
void func_0038BE60(void *, void (*)(void));
f32 func_0038BEC8(void *, f32, f32, f32);
void func_00536990(void *, u8);
s32 func_00536F1C(void *, s32);
s32 func_00537CAC(void *, f32);
s32 func_00538558(void *, f32, f32);
void func_0053A288(void *, f32);
s32 func_0053A330(void *, f32);
void func_0029FFB0(void);
extern u8 D_006925C8[];
extern void *D_006925DC, *D_006925E4, *D_006925EC, *D_006925F4, *D_00692604;
extern f32 D_0073FE68, D_0073FE74;

void func_0029FA38(void) {
    s32 var_t6;
    s32 var_t7;

    u8 *state = D_006925C8;
    if (state[4] == 0) {
        D_0073FE68 = 1.0f;
        state[4] = 1U;
    }
    func_0028419C();
    var_t6 = 1;
    var_t7 = 1;
    if (!(D_0073FE68 <= 0.0f)) {
        var_t6 = 0;
    }
    if (!(D_0073FE74 <= 0.0f)) {
        var_t7 = 0;
    }
    if (var_t6 & var_t7) {
        func_0053A330(D_00692604, 0.0f);
        func_0038BE60(D_006925C8, &func_0029FFB0);
    }
    func_00536990(D_006925DC, 0);
    func_00536F1C(D_006925E4, 0);
    func_00538558(D_006925F4, D_0073FE68, D_0073FE68);
    func_0053A288(D_00692604, D_0073FE74);
    func_00537CAC(D_006925EC, D_0073FE68);
    D_0073FE68 = func_0038BEC8(D_006925C8, D_0073FE68, 0.08f, 0.0f);
    D_0073FE74 = func_0038BEC8(D_006925C8, D_0073FE74, 0.16f, 0.0f);
}
