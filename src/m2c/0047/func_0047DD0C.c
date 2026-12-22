#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103CE8();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A4FA0;

void func_0047DD0C(M2C_UNK **arg0) {
    *arg0 = &D_006A4FA0;
    func_00103CE8(arg0);
    func_0041A3B0(arg0);
}
