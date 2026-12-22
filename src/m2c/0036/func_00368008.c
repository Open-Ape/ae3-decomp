#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_005B84B0(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_006981AC;

void func_00368008(void) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x18);
    func_005B84B0(temp_v0);
    D_006981AC = temp_v0;
}
