#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_004FA85C();                            /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006AE950;

void func_004FA97C(M2C_UNK **arg0) {
    *arg0 = &D_006AE950;
    func_004FA85C(arg0);
    *arg0 = &D_006A2E98;
    func_0041A3B0(arg0);
}
