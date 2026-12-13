#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A6F08;
extern M2C_UNK D_006A6F30;
extern M2C_UNK D_006A6F58;
extern M2C_UNK D_006A6F80;
extern M2C_UNK D_006A6FA8;
extern M2C_UNK D_006A6FD0;
extern M2C_UNK *D_0072C948;
extern s8 D_0072C9C0;
extern s8 D_0072C9D0;
extern s8 D_0072C9F8;
extern s8 D_0072CA30;
extern s8 D_0072CA88;
extern M2C_UNK *D_0072CAA8;
extern M2C_UNK *D_0072CAB0;
extern M2C_UNK *D_0072CAF0;
extern s8 D_0072CB30;
extern M2C_UNK *D_0072CBC0;
extern M2C_UNK *D_0072CBF0;

M2C_UNK **func_004A2FE0(void **arg0, s32 arg1, void **arg2) {
    M2C_UNK **var_v0;
    u32 temp_v0;

    temp_v0 = M2C_FIELD(*arg2, u32 (**)(void **), 0x24)(arg2);
    switch (temp_v0) {
    case 0:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072C9D0 == 0) {
            D_0072CBC0 = &D_006A6FD0;
            D_0072C9D0 = 1;
        }
        var_v0 = &D_0072CBC0;
        break;
    case 1:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CA30 == 0) {
            D_0072CAF0 = &D_006A6FA8;
            D_0072CA30 = 1;
        }
        var_v0 = &D_0072CAF0;
        break;
    case 2:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072C9F8 == 0) {
            D_0072CBF0 = &D_006A6F80;
            D_0072C9F8 = 1;
        }
        var_v0 = &D_0072CBF0;
        break;
    case 3:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CB30 == 0) {
            D_0072C948 = &D_006A6F58;
            D_0072CB30 = 1;
        }
        var_v0 = &D_0072C948;
        break;
    case 4:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072CA88 == 0) {
            D_0072CAA8 = &D_006A6F30;
            D_0072CA88 = 1;
        }
        var_v0 = &D_0072CAA8;
        break;
    case 5:
        M2C_FIELD(*arg0, void (**)(void **, s32, void **), 4)(arg0, arg1, arg2);
        if (D_0072C9C0 == 0) {
            D_0072CAB0 = &D_006A6F08;
            D_0072C9C0 = 1;
        }
        var_v0 = &D_0072CAB0;
        break;
    default:
        var_v0 = NULL;
        break;
    }
    return var_v0;
}
