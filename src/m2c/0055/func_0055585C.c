#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A6C4();                      /* extern */
M2C_UNK func_00255838();                            /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
M2C_UNK func_0036EE10();                            /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
M2C_UNK func_00555360();                      /* extern */
M2C_UNK func_005554AC();                      /* extern */
M2C_UNK func_00555500();                      /* extern */
extern M2C_UNK D_006A5AE8;
extern M2C_UNK D_006B09F8;

void func_0055585C(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    *arg0 = &D_006B09F8;
    var_s0 = arg0;
    func_00255838();
    func_0036EE10();
    func_00555500((u8 *)var_s0 + 0x14);
    func_005554AC((u8 *)var_s0 + 0x10);
    func_00555360((u8 *)var_s0 + 0xC);
    func_0015A6C4((u8 *)var_s0 + 8);
    *var_s0 = &D_006A5AE8;
    func_0041A3B0(var_s0);
    return;
}
