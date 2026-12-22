#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00243FB8(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern M2C_UNK **D_0064AE00;

void func_002856A8(void) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(4);
    func_00243FB8(temp_v0, 0x100);
    D_0064AE00 = temp_v0;
}
