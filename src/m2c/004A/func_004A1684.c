#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_0041A3B0();                      /* extern */
M2C_UNK func_004A1644();                      /* extern */
M2C_UNK func_004A1674();                      /* extern */
extern M2C_UNK D_006A65E8;
extern M2C_UNK D_006A67B8;
extern M2C_UNK D_006A6D10;
extern M2C_UNK D_006A6E90;

void func_004A1684(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A67B8;
    func_0020B3B8(arg0 + 0x658);
    func_0020B3B8(var_s0 + 0x630);
    func_004A1644(var_s0 + 0x5D0);
    M2C_FIELD(var_s0, M2C_UNK **, 0x3B0) = &D_006A6E90;
    M2C_FIELD(var_s0, M2C_UNK **, 0x340) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x2C0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x290) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x260) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x210) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x1D0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x1A0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x180) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0xF0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0xC0) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x50) = &D_006A65E8;
    M2C_FIELD(var_s0, M2C_UNK **, 0x20) = &D_006A65E8;
    func_004A1674(var_s0 + 0x14);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &D_006A6D10;
    func_0041A3B0(var_s0);
    return;
}
