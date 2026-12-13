#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AA160;
extern M2C_UNK D_006AA1B8;
extern M2C_UNK D_006AA210;
extern M2C_UNK D_006AA268;
extern M2C_UNK D_006AA2C0;
extern s8 D_0072CCA0;
extern s8 D_0072CCA8;
extern s8 D_0072CCB0;
extern s8 D_0072CCD0;
extern s8 D_0072CCE8;
extern M2C_UNK *D_0072CD50;
extern M2C_UNK *D_0072CF38;
extern M2C_UNK *D_0072D0C0;
extern M2C_UNK *D_0072D0F0;
extern M2C_UNK *D_0072D338;

M2C_UNK **func_004BBE70(void **arg0, s32 arg1, void **arg2) {
    M2C_UNK **var_v0;
    u32 temp_v0;

    temp_v0 = M2C_FIELD(*arg2, u32 (**)(void **), 0xCC)(arg2);
    switch (temp_v0) {
    case 0:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CCA8 == 0) {
            D_0072D338 = &D_006AA2C0;
            D_0072CCA8 = 1;
        }
        var_v0 = &D_0072D338;
        break;
    case 1:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CCB0 == 0) {
            D_0072CF38 = &D_006AA268;
            D_0072CCB0 = 1;
        }
        var_v0 = &D_0072CF38;
        break;
    case 2:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CCD0 == 0) {
            D_0072CD50 = &D_006AA210;
            D_0072CCD0 = 1;
        }
        var_v0 = &D_0072CD50;
        break;
    case 3:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CCE8 == 0) {
            D_0072D0C0 = &D_006AA1B8;
            D_0072CCE8 = 1;
        }
        var_v0 = &D_0072D0C0;
        break;
    case 4:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CCA0 == 0) {
            D_0072D0F0 = &D_006AA160;
            D_0072CCA0 = 1;
        }
        var_v0 = &D_0072D0F0;
        break;
    default:
        var_v0 = NULL;
        break;
    }
    return var_v0;
}
