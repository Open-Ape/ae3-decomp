#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);
extern M2C_UNK D_006AE868;

M2C_UNK **func_00235918(void) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0xC);
    *temp_v0 = &D_006AE868;
    return temp_v0;
}
