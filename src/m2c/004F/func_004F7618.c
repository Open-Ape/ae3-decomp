#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3B8();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006AEA80;

void func_004F7618(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006AEA80;
    var_s0 = arg0;
    func_004F74F8(arg0);
    func_0020B3B8((u8 *)var_s0 + 0x114);
    func_0020B3B8((u8 *)var_s0 + 0x10C);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
