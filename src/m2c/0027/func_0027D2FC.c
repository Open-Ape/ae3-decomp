#include "common.h"
#include "m2c_macros.h"

void func_0027B50C();
void func_00441F40();
void func_0051AEA0();
M2C_UNK func_0051C52C();
extern M2C_UNK Scene_Ambient_vtable;

s32 func_0027D2FC(void *arg0, s32 arg1) {
    u8 sp[0x80] __attribute__((aligned(16)));
    M2C_UNK **temp_s0_2;
    s32 temp_s0;
    s32 temp_s0_3;
    void *temp_s1;
    void *temp_t5;

    temp_s1 = M2C_FIELD(arg0, void **, 0x28);
    temp_s0_2 = M2C_FIELD(temp_s1, M2C_UNK ***, 0x38);
    if (temp_s0_2 != M2C_FIELD(temp_s1, s32 *, 0x3C)) {
        if (temp_s0_2 != NULL) {
            func_0051C52C(temp_s0_2, arg1);
            *temp_s0_2 = &Scene_Ambient_vtable;
        }
        M2C_FIELD(temp_s1, M2C_UNK ***, 0x38) = (M2C_UNK **) (M2C_FIELD(temp_s1, M2C_UNK ***, 0x38) + 20);
    } else {
        func_0051AEA0(temp_s1 + 0x30, temp_s0_2, arg1);
    }
    temp_t5 = M2C_FIELD(arg0, void **, 0x28);
    temp_s0_3 = ((s32) (M2C_FIELD(temp_t5, s32 *, 0x38) - M2C_FIELD(temp_t5, s32 *, 0x34)) >> 4) * 0xCCCCCCCD;
    func_00441F40(sp);
    temp_s0 = temp_s0_3 + 0xFFF;
    M2C_FIELD(sp, s32 *, 0x70) = -1;
    M2C_FIELD(sp, s32 *, 0x74) = temp_s0;
    func_0027B50C(M2C_FIELD(arg0, void **, 0x28), sp);
    return temp_s0;
}
