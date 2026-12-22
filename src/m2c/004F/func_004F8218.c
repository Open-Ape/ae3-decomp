#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_004F8144();                            /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006AEA48;

void func_004F8218(M2C_UNK **arg0) {
    *arg0 = &D_006AEA48;
    func_004F8144(arg0);
    *arg0 = &D_006A2E98;
    func_0041A3B0(arg0);
}
