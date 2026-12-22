#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C();                            /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B3F20;

void func_005B6B3C(M2C_UNK **arg0) {
    *arg0 = &D_006B3F20;
    func_001EF33C(arg0);
    func_0041A3B0(arg0);
}
