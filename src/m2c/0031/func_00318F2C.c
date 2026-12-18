#include "common.h"
#include "m2c_macros.h"
void func_00101298();
u8 func_001DA880();
u8 func_001DB164();
u8 func_001DB798();
s32 func_00318750();
void func_003187B0();
void func_00318E7C();
void func_0031A4E0();
void func_0036EDE8(void *);
void func_0049A688();
extern s8 D_0072C7A0;
extern s8 D_00771798;

s32 func_00318F2C(void *arg0) {
    void *temp_a0;
    s32 temp_a1;
    s32 temp_a1_2;
    s32 temp_a2;
    s32 var_v0;
    s8 *var_s1;
    void *var_s0;
    void *var_s2;

    var_v0 = 0;
    var_s0 = arg0;
    if (M2C_FIELD(arg0, s32 *, 8) != 0) {
        M2C_FIELD(arg0, s8 *, 0x63) = 0;

        if (M2C_FIELD(arg0, s32 *, 0x4C) != 0) {
            func_00101298();
            do {
            } while (func_00318750(M2C_FIELD(var_s0, s32 *, 0x44), M2C_FIELD(var_s0, s32 *, 0x4C)) != 0);
            func_003187B0(M2C_FIELD(var_s0, s32 *, 0x44), M2C_FIELD(var_s0, s32 *, 0x4C));
            do {
            } while (func_00318750(M2C_FIELD(var_s0, s32 *, 0x48), M2C_FIELD(var_s0, s32 *, 0x4C)) != 0);
            func_003187B0(M2C_FIELD(var_s0, s32 *, 0x48), M2C_FIELD(var_s0, s32 *, 0x4C));

        }
        if (D_0072C7A0 == 0) {
            func_0049A688(&D_00771798);
            D_0072C7A0 = 1;
        }
        temp_a1 = M2C_FIELD(var_s0, s32 *, 0x10);
        var_s1 = &D_00771798;
        if (temp_a1 >= 0) {
            func_001DA880(var_s1, temp_a1, 1, 0);
            func_001DB798(var_s1, M2C_FIELD(var_s0, s32 *, 0x10));
        }
        temp_a1_2 = M2C_FIELD(var_s0, s32 *, 0xC);
        var_s2 = var_s0 + 0xC;
        if (temp_a1_2 >= 0) {
            func_001DA880(var_s1, temp_a1_2, 1, 0);
            func_001DB798(var_s1, M2C_FIELD(var_s0, s32 *, 0xC));
        }
        func_00318E7C(var_s0);
        temp_a0 = M2C_FIELD(var_s0, void **, 0x18);
        if (temp_a0 != 0) {
            func_0036EDE8(temp_a0);
            M2C_FIELD(var_s0, void **, 0x18) = NULL;
        }
        temp_a2 = M2C_FIELD(var_s0, s32 *, 0x14);
        if (temp_a2 >= 0) {
            func_001DB164(var_s1, var_s2, temp_a2);
            func_001DA880(var_s1, M2C_FIELD(var_s0, s32 *, 0xC), 1, 0);
            func_001DB798(var_s1, M2C_FIELD(var_s0, s32 *, 0xC));
            M2C_FIELD(var_s0, s32 *, 0x14) = -1;
        }
        M2C_FIELD(var_s0, s32 *, 8) = 0;
        func_0031A4E0();
        var_v0 = 1;
    }
    return var_v0;
}
