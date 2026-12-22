#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0044E454(M2C_UNK **);                  /* extern */
extern u8 D_00630274;
extern M2C_UNK **D_00630278;

void func_0010C57C(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00630278;
    D_00630274 = 1;
    if (temp_s0 != NULL) {
        func_0044E454(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00630278 = NULL;
}
