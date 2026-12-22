#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0018A634();                            /* extern */
M2C_UNK func_0019AA74();                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);   /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006A2E98;
extern M2C_UNK D_006A7C20;

void func_004B4C4C(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006A7C20;
    var_s0 = arg0;
    func_0018A634();
    func_0019AA74((u8 *)var_s0 + 0x90);
    *var_s0 = &D_006A2E98;
    func_0041A3B0(var_s0);
    return;
}
