#include "common.h"
#include "m2c_macros.h"

void func_0025B4E8(void *arg0, void *arg1, s32 arg2) {
    M2C_UNK *temp_t6;
    M2C_UNK *temp_t7;

    temp_t6 = arg0 + 0x30;
    if (arg1 != NULL) {
        M2C_FIELD(arg0, void **, 0x30) = arg1;
        M2C_FIELD(arg0, M2C_UNK **, 0x34) = (M2C_UNK *) M2C_FIELD(arg1, M2C_UNK **, 4);
        M2C_FIELD(arg1, M2C_UNK **, 4) = temp_t6;
        temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 0x34);
        if (temp_t7 != NULL) {
            *temp_t7 = temp_t6;
        }
    }
    M2C_FIELD(arg0, s32 *, 0x38) = arg2;
}
