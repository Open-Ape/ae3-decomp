#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                  /* extern */
void func_001661EC();                 /* static */
extern M2C_UNK D_006A5DC0;
extern M2C_UNK D_006A5DE8;

void func_001606C8(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006A5DC0;
    var_s0 = arg0;
    M2C_FIELD(arg0, M2C_UNK **, 0x30) = &D_006A5DE8;
    func_001661EC((u8 *)arg0 + 0x30);
    func_0041A3B0(var_s0);
    return;
}
