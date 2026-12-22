#include "common.h"
#include "m2c_macros.h"

s32 func_0018B5E8(void *, M2C_UNK);                 /* extern */
M2C_UNK func_001B010C(void *, s32);                 /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
extern M2C_UNK D_006ACCB8;
extern s128 D_00734CC0;
extern s8 D_00735088;
extern M2C_UNK *D_00735160;

void func_001B2018(s32 arg0, s32 arg1, void *arg2) {
    void *var_s0;

    var_s0 = arg2;
    if (D_00735088 == 0) {
        D_00735088 = 1;
        D_00735160 = &D_006ACCB8;
    }
    M2C_FIELD(var_s0, s32 *, 0x5EC) = 0;
    M2C_FIELD(var_s0, s8 *, 0x5F0) = 0;
    M2C_FIELD(var_s0, s128 **, 0x5E4) = &D_00734CC0;
    M2C_FIELD(var_s0, s8 *, 0x5F2) = 0;
    M2C_FIELD(var_s0, M2C_UNK ***, 0x5FC) = &D_00735160;
    func_0018B5E8(arg2 + 0x608, 3);
    func_001B010C(var_s0 + 0x10, M2C_FIELD(var_s0, s32 *, 0x700));
    M2C_FIELD(var_s0, s32 *, 0x6FC) = 0;
}
