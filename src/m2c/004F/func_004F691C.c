#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_004F6838();                            /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006AEAB8;

void func_004F691C(M2C_UNK **arg0) {
    *arg0 = &D_006AEAB8;
    func_004F6838(arg0);
    *arg0 = &D_006A2E98;
    func_0041A3B0(arg0);
}
