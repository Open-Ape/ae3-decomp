#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002A7E20();                  /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_0053D558();          /* extern */

void func_002A8A74(void *arg0) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;
    M2C_UNK **temp_v0_2;

    temp_v0 = func_0041B800(0x210);
    func_002A7E20(temp_v0);
    M2C_FIELD(arg0, M2C_UNK ***, 4) = temp_v0;
    temp_v0_2 = func_0041B800(4);
    func_0053D558(temp_v0_2, sp);
    M2C_FIELD(arg0, M2C_UNK ***, 0) = temp_v0_2;
}
