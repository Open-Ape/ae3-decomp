#include "common.h"
#include "m2c_macros.h"

void func_0038D9CC();
void func_0038DBF8(s32, f32, u8);
s32 func_0038E4BC();
void func_0038EFC8(s32, f32);
void func_0038F5D4(s32, s32, f32);
extern s32 D_006E4150;

void func_004E4F60(void *arg0) {
    void *var_s1;

    var_s1 = arg0;
    if ((M2C_FIELD(arg0, u8 *, 0x3C) | M2C_FIELD(arg0, u8 *, 0x3D)) != 0) {
        func_0038D9CC(M2C_FIELD(arg0, s32 *, 0), 8);
        func_0038EFC8(M2C_FIELD(var_s1, s32 *, 0), M2C_FIELD(var_s1, f32 *, 0x28));
    }
    if ((M2C_FIELD(var_s1, u8 *, 0x3C) ^ 1) & (M2C_FIELD(var_s1, u8 *, 0x3D) ^ 1)) {
        func_0038D9CC(M2C_FIELD(var_s1, s32 *, 4), 8);
        func_0038EFC8(M2C_FIELD(var_s1, s32 *, 4), M2C_FIELD(var_s1, f32 *, 0x2C));
    }
    func_0038D9CC(M2C_FIELD(var_s1, s32 *, 8), 8);
    func_0038EFC8(M2C_FIELD(var_s1, s32 *, 8), M2C_FIELD(var_s1, f32 *, 0x30));
    func_0038D9CC(M2C_FIELD(var_s1, s32 *, 0xC), 8);
    func_0038EFC8(M2C_FIELD(var_s1, s32 *, 0xC), M2C_FIELD(var_s1, f32 *, 0x34));
    func_0038D9CC(M2C_FIELD(var_s1, s32 *, 0x10), 8);
    func_0038EFC8(M2C_FIELD(var_s1, s32 *, 0x10), M2C_FIELD(var_s1, f32 *, 0x38));
    if (M2C_FIELD(var_s1, u8 *, 0x3C) != 0) {
        M2C_FIELD(var_s1, f32 *, 0x40) *= 1.086f;
        if (M2C_FIELD(var_s1, f32 *, 0x40) >= 1.0f) {
            M2C_FIELD(var_s1, f32 *, 0x40) = 1.0f;
        }
    } else if (M2C_FIELD(var_s1, u8 *, 0x3D) != 0) {
        M2C_FIELD(var_s1, f32 *, 0x40) *= 0.913f;
        if (M2C_FIELD(var_s1, f32 *, 0x40) <= 0.0f) {
            M2C_FIELD(var_s1, f32 *, 0x40) = 0.0f;
        }
    }
    func_0038DBF8(M2C_FIELD(var_s1, s32 *, 8), M2C_FIELD(var_s1, f32 *, 0x40), 0);
    func_0038DBF8(M2C_FIELD(var_s1, s32 *, 0xC), M2C_FIELD(var_s1, f32 *, 0x40), 0);
    func_0038DBF8(M2C_FIELD(var_s1, s32 *, 0x10), M2C_FIELD(var_s1, f32 *, 0x40), 0);
    func_0038F5D4(M2C_FIELD(var_s1, s32 *, 0), func_0038E4BC(M2C_FIELD(var_s1, s32 *, 0), &D_006E4150), 0.0f);
    func_0038F5D4(M2C_FIELD(var_s1, s32 *, 4), func_0038E4BC(M2C_FIELD(var_s1, s32 *, 4), &D_006E4150), 0.0f);
}
