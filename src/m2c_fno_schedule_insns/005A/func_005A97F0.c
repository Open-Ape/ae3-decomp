/* matching device: -fno-schedule-insns preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, s32, f32);
s32 func_00343800();
M2C_UNK func_00343FB8();
void *func_00344DA0();
void func_00345570(void *, f32);
M2C_UNK func_003488F8();
void func_00348C24();
M2C_UNK func_003497A8();
void func_00349B50();
void func_00349BDC();
s32 func_00350754();
s32 func_00350FA8();
s32 func_0036F508();
extern M2C_UNK D_00698E48;
extern M2C_UNK D_00710748;
extern M2C_UNK D_007108D0;
extern M2C_UNK D_007108E8;
extern M2C_UNK D_007108F8;

void func_005A97F0(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    f32 var_f2;
    s32 temp_t7;
    s32 temp_t7_2;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    func_00345570(temp_s1, 0.9f);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x40) - 1;
    M2C_FIELD(arg0, s32 *, 0x40) = temp_t7;
    if (temp_t7 == 0) {
        temp_s0 = temp_s1 + 0x3D0;
        func_00349BDC(temp_s0, &D_007108D0, 0);
#ifdef VERSION_SCPS_15096
        func_003497A8(temp_s0, (func_0036F508(&D_00698E48, 0, 2) != 0) ? 0x23 : 0x24);
#else
        func_003497A8(temp_s0, (func_0036F508(&D_00698E48, 0, 2) != 0) ? 0x24 : 0x25);
#endif
    }
    if ((func_00350754(temp_s1 + 0x300) != 0) && (M2C_FIELD(arg0, u8 *, 0x49) == 0)) {
        func_00350FA8(sp, &D_007108E8);
        M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s1), sp, 0, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
        func_003488F8(temp_s1 + 0x3D0);
        M2C_FIELD(arg0, u8 *, 0x49) = 1U;
    }
    if (M2C_FIELD(arg0, u8 *, 0x49) != 0) {
        var_f2 = 6.0f;
        if (!(M2C_FIELD(temp_s1, f32 *, 0x344) > M2C_FIELD(temp_s1, f32 *, 0x5C))) {
            var_f2 = 0.0f;
        }
        M2C_FIELD(temp_s1, f32 *, 0x250) = var_f2;
        M2C_FIELD(temp_s1, s32 *, 0x240) = 0;
        M2C_FIELD(temp_s1, f32 *, 0x24C) = var_f2;
        M2C_FIELD(temp_s1, f32 *, 0x254) = var_f2;
        M2C_FIELD(temp_s1, s32 *, 0x244) = 0;
    } else {
        if (M2C_FIELD(arg0, u8 *, 0x48) != 0) {
            if (func_00343800(temp_s1) == 0) {
                M2C_FIELD(arg0, u8 *, 0x48) = 0U;
                temp_s0_2 = temp_s1 + 0x3D0;
                func_00349B50(temp_s0_2, &D_007108F8);
                func_00348C24(temp_s0_2, 3);
            }
        }
        func_00343FB8(temp_s1);
        temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x44) - 1;
        M2C_FIELD(arg0, s32 *, 0x44) = temp_t7_2;
#ifdef VERSION_SCPS_15096
        if (temp_t7_2 == 0) {
            temp_s0_3 = temp_s1 + 0x3D0;
            func_00349B50(temp_s0_3, &D_00710748);
            func_00348C24(temp_s0_3, 4);
        }
#else
        if ((temp_t7_2 == 0) && (func_00343800(temp_s1) == 0)) {
            temp_s0_3 = temp_s1 + 0x3D0;
            func_00349B50(temp_s0_3, &D_00710748);
            func_00348C24(temp_s0_3, 4);
        }
#endif
    }
}
