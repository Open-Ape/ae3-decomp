#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern s32 D_00697D40;

void func_0035CA1C(void *arg0) {
    M2C_UNK **temp_t7;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK ***, 0x8C);
    if (temp_t7 != NULL) {
        func_0041A3B0(temp_t7);
    }
    D_00697D40 -= 1;
}
