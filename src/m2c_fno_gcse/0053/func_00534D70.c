/* matching device: -fno-gcse preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"
void func_002B44C4();
void func_002B450C();
M2C_UNK func_002B4558();
M2C_UNK func_002B461C();
void func_002B4FB8(void *, M2C_UNK *, f32, f32);
void func_002B5248();
M2C_UNK func_0031A600();
void func_0031A7D8(s32, s32, s32, s32, s32, s32, u8);
extern s32 D_00635480;
extern s32 D_00649DC4;
extern M2C_UNK D_006F2BB0;
extern M2C_UNK D_006F2BB8;
extern M2C_UNK D_006F2BC0;
extern M2C_UNK D_006F2BD0;
extern M2C_UNK D_006F2BE0;
extern M2C_UNK D_006F2BF0;
extern M2C_UNK D_006F2C00;

/* The label with the two states. The older code forms its address in every call. */
#ifdef VERSION_SCPS_15096
#define LABEL (arg0 + 0x178)
#else
#define LABEL temp_s0
#endif

void func_00534D70(void *arg0) {
#ifndef VERSION_SCPS_15096
    M2C_UNK *temp_s0;
#endif
    s32 temp_a0;
#ifndef VERSION_SCPS_15096
    s32 width = D_00649DC4;
#endif
    void *temp_s0_2;

    u32 off = M2C_FIELD(arg0, s32 *, 0xB4) * 0x50;
    temp_a0 = M2C_FIELD((void *)((u32)arg0 + off), s32 *, 0x20);
    if (temp_a0 >= 0) {
#ifdef VERSION_SCPS_15096
        func_0031A7D8(temp_a0, 0x7000, 0x7200, M2C_FIELD(arg0, s32 *, 0x1DC), 0, 9, 0);
#else
        if (D_00635480 == 0) {
            func_0031A7D8(temp_a0, 0x7000, (0x800 - (width / 2)) * 0x10, M2C_FIELD(arg0, s32 *, 0x1DC), 0, 9, 0);
        } else {
            func_0031A600(temp_a0, 0x7000, (0x800 - (width / 2)) * 0x10, 0x2000, width * 16, 0x80808080, 0, 9, 0);
        }
#endif
    }
#ifndef VERSION_SCPS_15096
    temp_s0 = arg0 + 0x178;
#endif
    if (M2C_FIELD(arg0, u8 *, 0x1E0) != 0) {
        func_002B4558(LABEL, &D_006F2BB0);
        func_002B461C(LABEL, &D_006F2BB8);
        func_002B44C4(LABEL, &D_006F2BC0);
        func_002B44C4(LABEL, &D_006F2BD0);
        func_002B450C(LABEL, &D_006F2BE0);
    } else {
        func_002B461C(LABEL, &D_006F2BB0);
        func_002B4558(LABEL, &D_006F2BB8);
        func_002B450C(LABEL, &D_006F2BC0);
        func_002B450C(LABEL, &D_006F2BD0);
        func_002B44C4(LABEL, &D_006F2BE0);
    }
    temp_s0_2 = arg0 + 0x178;
    func_002B5248(arg0 + 0xB8);
    func_002B5248(arg0 + 0x118);
    func_002B5248(temp_s0_2);
    func_002B4FB8(temp_s0_2, &D_006F2BF0, 0.05f, 0.0f);
    func_002B4FB8(temp_s0_2, &D_006F2C00, 0.05f, 0.0f);
    func_002B4FB8(temp_s0_2, &D_006F2BE0, 0.05f, 0.0f);
}
