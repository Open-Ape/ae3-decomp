#include "common.h"
#include "m2c_macros.h"

void *_Znwj(M2C_UNK);
void func_002037C8();
s32 func_0022C86C();
s32 func_0022CB2C();
void func_0027A14C();
void func_0027A674();
void func_004F0668();

void func_004F07A8(void *arg0) {
    void *temp_s2;
    s32 temp_v0_2;
    void *temp_v0;

    if ((M2C_FIELD(arg0, void **, 0x40) == NULL) && (func_0022C86C(arg0 + 0x20) != 0)) {
        temp_v0 = _Znwj(8);
        func_004F0668(temp_v0);
        M2C_FIELD(arg0, void **, 0x40) = temp_v0;
    }
    temp_s2 = arg0 + 0x20;
    func_0027A14C(temp_s2, 0);
    temp_v0_2 = func_0022CB2C(temp_s2);
    M2C_FIELD(arg0, s32 *, 0x10) = temp_v0_2;
    if (temp_v0_2 != 0) {
        if (temp_v0_2 == 1) {
            func_002037C8();
            goto block_6;
        }
    } else {
block_6:
        func_0027A674();
    }
    M2C_FIELD(arg0, _Bool *, 6) = 1;
}
