#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00417228();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006B7970;

void func_00623498(M2C_UNK **arg0) {
    *arg0 = &D_006B7970;
    func_00417228(arg0);
    func_0041A3B0(arg0);
}
