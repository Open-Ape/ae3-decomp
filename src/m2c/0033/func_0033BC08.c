#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_005A3D34();

void func_0033BC08(s128 *arg0, s128 *arg1) {
    M2C_FIELD(arg0, s128 **, 0) = arg1;
    M2C_FIELD(arg0, s8 *, 4) = 1;
    M2C_FIELD(arg0, s128 *, 0x10) = 0;
    func_005A3D34((u8 *)arg0 + 0x20);
}
