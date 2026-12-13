#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A7490;
extern M2C_UNK D_006A7500;
extern M2C_UNK D_006A7570;
extern M2C_UNK D_006A75E0;
extern M2C_UNK D_006A7650;
extern M2C_UNK *D_0072C970;
extern M2C_UNK *D_0072C9A8;
extern M2C_UNK *D_0072C9B0;
extern s8 D_0072C9B8;
extern s8 D_0072CA18;
extern M2C_UNK *D_0072CA60;
extern s8 D_0072CA98;
extern M2C_UNK *D_0072CAE0;
extern s8 D_0072CB48;
extern s8 D_0072CBC8;

M2C_UNK **func_004A415C(void **arg0, s32 arg1, void **arg2) {
    M2C_UNK **var_v0;
    u32 temp_v0;

    temp_v0 = M2C_FIELD(*arg2, u32 (**)(void **), 0x124)(arg2);
    switch (temp_v0) {
    case 0:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CA18 == 0) {
            D_0072C9A8 = &D_006A75E0;
            D_0072CA18 = 1;
        }
        var_v0 = &D_0072C9A8;
        break;
    case 1:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CA98 == 0) {
            D_0072CAE0 = &D_006A7570;
            D_0072CA98 = 1;
        }
        var_v0 = &D_0072CAE0;
        break;
    case 2:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CBC8 == 0) {
            D_0072CA60 = &D_006A7500;
            D_0072CBC8 = 1;
        }
        var_v0 = &D_0072CA60;
        break;
    case 3:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072C9B8 == 0) {
            D_0072C970 = &D_006A7490;
            D_0072C9B8 = 1;
        }
        var_v0 = &D_0072C970;
        break;
    case 4:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CB48 == 0) {
            D_0072C9B0 = &D_006A7650;
            D_0072CB48 = 1;
        }
        var_v0 = &D_0072C9B0;
        break;
    default:
        var_v0 = NULL;
        break;
    }
    return var_v0;
}
