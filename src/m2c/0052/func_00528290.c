#include "common.h"
#include "m2c_macros.h"

void func_0038DC78(s32, s32, s32, f32);
extern s32 D_00649910[];

void func_00528290(void *arg0, s32 arg1, f32 fparg0) {
    f32 var_f12;
    f32 var_f20;
    s32 var_a1;

    s32 *state = D_00649910;
    var_f20 = fparg0;
    switch (arg1) {
    case 1:
        if (state[12] != 2) {
            var_f20 = 0.0f;
        }
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x18), 0, var_f20);
        var_f12 = var_f20;
        var_a1 = M2C_FIELD(arg0, s32 *, 0x38);
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), var_a1, 0, var_f12);
        return;
    case 2:
        if (state[13] != 2) {
            var_f20 = 0.0f;
        }
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x1C), 0, var_f20);
        var_f12 = var_f20;
        var_a1 = M2C_FIELD(arg0, s32 *, 0x3C);
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), var_a1, 0, var_f12);
        return;
    case 3:
        if (state[14] != 2) {
            var_f20 = 0.0f;
        }
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x20), 0, var_f20);
        var_f12 = var_f20;
        var_a1 = M2C_FIELD(arg0, s32 *, 0x40);
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), var_a1, 0, var_f12);
        return;
    case 4:
        if (state[8] != 2) {
            var_f20 = 0.0f;
        }
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 8), 0, var_f20);
        var_f12 = var_f20;
        var_a1 = M2C_FIELD(arg0, s32 *, 0x28);
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), var_a1, 0, var_f12);
        return;
    case 5:
        if (state[9] != 2) {
            var_f20 = 0.0f;
        }
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0xC), 0, var_f20);
        var_f12 = var_f20;
        var_a1 = M2C_FIELD(arg0, s32 *, 0x2C);
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), var_a1, 0, var_f12);
        return;
    case 6:
        if (state[10] != 2) {
            var_f20 = 0.0f;
        }
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x10), 0, var_f20);
        var_f12 = var_f20;
        var_a1 = M2C_FIELD(arg0, s32 *, 0x30);
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), var_a1, 0, var_f12);
        return;
    case 7:
        if (state[11] != 2) {
            var_f20 = 0.0f;
        }
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x14), 0, var_f20);
        var_f12 = var_f20;
        var_a1 = M2C_FIELD(arg0, s32 *, 0x34);
        func_0038DC78(M2C_FIELD(arg0, s32 *, 0), var_a1, 0, var_f12);
        return;
    default:
        return;
    }
}
