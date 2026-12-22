#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();                            /* extern */
M2C_UNK func_0019496C();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A7F20;

void func_004B3170(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006A7F20;
    var_s0 = arg0;
    func_0018A634();
    func_0019496C((u8 *)var_s0 + 0xA0);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
