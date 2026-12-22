#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EEA8C();                  /* extern */
s32 func_001EEE34();                          /* extern */
s32 func_001EEE40();                      /* extern */
M2C_UNK *func_003704E8();                        /* extern */
s32 func_003705AC();                                /* extern */
M2C_UNK **func_0041B800();                   /* extern */
extern s32 D_0063F9B0;
extern M2C_UNK **D_0063F9B4;

void func_001EEE68(void) {
    M2C_UNK **temp_v0;
    M2C_UNK *temp_s0;

    temp_v0 = func_0041B800(0x18);
    func_001EEA8C(temp_v0);
    D_0063F9B4 = temp_v0;
    D_0063F9B0 = func_001EEE40(temp_v0);
    temp_s0 = func_003704E8(func_001EEE34());
    M2C_FIELD(temp_s0, s32 *, 0x10) = func_003705AC();
    M2C_FIELD(func_003704E8(func_001EEE34()), s32 *, 0xC) = (s32) D_0063F9B0;
}
