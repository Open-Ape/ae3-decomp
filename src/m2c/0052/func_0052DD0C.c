#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006B0130;

void func_0052DD0C(M2C_UNK **arg0) {
    *arg0 = &D_006B0130;
    func_0036EE10();
    *arg0 = &D_006A5AE8;
    func_0041A3B0(arg0);
}
