#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332734();                  /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B2DE8;

void func_0059A4C8(M2C_UNK **arg0) {
    *arg0 = &D_006B2DE8;
    func_00332734(arg0);
    func_0041A3B0(arg0);
}
