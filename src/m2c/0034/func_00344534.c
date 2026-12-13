#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, s32, f32);
void *func_0031B15C(void *);
void *func_00344D90(void *);
s32 func_00350F54(s32, s32, void *);
s32 func_0034367C(void *, s32, M2C_UNK);
s32 func_00350B7C(s32);

void func_00344534(void *arg0, s32 arg1) {
    s128 record[3];
    f32 temp_f20;
    f32 temp_f21;
    s32 temp_s0;
    s32 temp_v0;
    void *temp_t7;

    if (M2C_FIELD(arg0, s32 *, 0x848) != arg1) {
        M2C_FIELD(arg0, s32 *, 0x848) = arg1;
        if (M2C_FIELD(arg0, u8 *, 0x43C) != 0) {
            temp_v0 = func_0034367C(arg0, M2C_FIELD(M2C_FIELD(func_00344D90(arg0), void **, 8), s32 *, 0x148) + 9, -1);
            if (func_00350B7C(temp_v0) != 0) {
                func_00350F54((s32)record, temp_v0, (u8 *)M2C_FIELD(M2C_FIELD(func_00344D90(arg0), void **, 8), void **, 0x148) + 0x20);
                temp_f21 = M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(arg0), void **, 8), void **, 0x148), f32 *, 0x30);
                temp_s0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(arg0), void **, 8), void **, 0x148), s32 *, 0x40);
                temp_f20 = M2C_FIELD(M2C_FIELD(M2C_FIELD(func_00344D90(arg0), void **, 8), void **, 0x148), f32 *, 0x34);
                temp_t7 = M2C_FIELD(func_0031AF8C(func_0031B15C(M2C_FIELD(func_00344D90(arg0), void **, 8)), record, 6, temp_f20), void **, 0x140);
                M2C_FIELD(temp_t7, f32 *, 0x30) = temp_f21;
                M2C_FIELD(temp_t7, s32 *, 0x40) = temp_s0;
            }
        }
    }
}
