#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF084();                 /* extern */
s32 func_003705AC();                                /* extern */
M2C_UNK **func_0041B800();                   /* extern */
M2C_UNK func_004CA9E8();          /* extern */
extern M2C_UNK D_006AD538;

void func_001E28F0(void *arg0) {
    u8 sp[0x10];
    M2C_UNK **temp_v0;

    func_001EF084(arg0, func_003705AC());
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006AD538;
    temp_v0 = func_0041B800(0xC);
    func_004CA9E8(temp_v0, sp);
    M2C_FIELD(arg0, M2C_UNK ***, 0x14) = temp_v0;
}
