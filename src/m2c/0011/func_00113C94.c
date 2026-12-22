#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_00481B38(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A51D0;

M2C_UNK **func_00113C94(s32 arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK **temp_v0_2;

    temp_v0 = func_0041B800(0x60);
    func_00111B14(temp_v0, arg0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = (M2C_UNK *) &D_006A51D0;
    temp_v0_2 = func_0041B800(0x22B0);
    func_00481B38(temp_v0_2);
    M2C_FIELD(temp_v0, M2C_UNK ***, 0x5C) = temp_v0_2;
    return temp_v0;
}
