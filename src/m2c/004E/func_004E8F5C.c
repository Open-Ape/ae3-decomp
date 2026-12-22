#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00255838();                            /* extern */
M2C_UNK func_00288530(M2C_UNK);                     /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006AE410;

void func_004E8F5C(M2C_UNK **arg0) {
    M2C_UNK **temp_s1;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AE410;
    temp_s1 = M2C_FIELD(arg0, M2C_UNK ***, 8);
    if (temp_s1 != NULL) {
        func_00288530(3);
        func_0041A3B0(temp_s1);
    }
    func_00255838();
    func_0036EE10();
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5AE8;
    func_0041A3B0(arg0);
}
