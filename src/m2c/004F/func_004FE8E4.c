#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00240E50();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006AEB98;
extern M2C_UNK D_006AEC78;

void func_004FE8E4(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AEB98;
    func_00240E50((u8 *)arg0 + 0x60);
    *var_s0 = &D_006AEC78;
    func_0041A3B0(var_s0);
    return;
}
