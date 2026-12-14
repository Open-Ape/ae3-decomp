#include "common.h"
#include "m2c_macros.h"
void func_0033A404();
s32 func_0033A9D8();
s32 func_00354AA4();
void func_00441F40();

void func_0033C3E0(void *arg0) {
    u8 sp[0x40];
    void *temp_t7;
    void *temp_t7_2;

    if (M2C_FIELD(arg0, s32 *, 8) != 0) {
        func_00441F40(sp);
        func_00354AA4(M2C_FIELD(arg0, s32 *, 8), sp);
        func_0033A404(M2C_FIELD(arg0, void **, 4), sp);
        temp_t7 = M2C_FIELD(arg0, void **, 4);
        M2C_FIELD(temp_t7, f32 *, 0x28) = 5.0f;
        M2C_FIELD(temp_t7, f32 *, 0x2C) = 50.0f;
    }
    temp_t7_2 = M2C_FIELD(arg0, void **, 4);
    if (temp_t7_2 != NULL) {
        func_0033A9D8(temp_t7_2);
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0), void (**)(void *), 8)(arg0);
}
