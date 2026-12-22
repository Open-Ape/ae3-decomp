#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();                            /* extern */
M2C_UNK func_001B3728();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_004B398C();                      /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A7E18;

void func_004B3C88(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006A7E18;
    var_s0 = arg0;
    func_0018A634();
    func_001B3728((u8 *)var_s0 + 0xB0);
    func_004B398C((u8 *)var_s0 + 0x64);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
