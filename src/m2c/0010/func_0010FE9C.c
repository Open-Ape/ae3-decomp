#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B8F0(M2C_UNK **);                  /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_00452C14(M2C_UNK **, M2C_UNK *, M2C_UNK); /* extern */
extern M2C_UNK D_006BA488;

void func_0010FE9C(void) {
    M2C_UNK **temp_v0;

    temp_v0 = func_0041B800(0x110);
    func_00452C14(temp_v0, &D_006BA488, 2);
    func_0020B8F0(temp_v0);
}
