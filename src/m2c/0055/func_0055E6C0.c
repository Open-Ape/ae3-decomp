#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);         /* extern */
M2C_UNK func_00314A9C();                      /* extern */
M2C_UNK func_0031508C();                      /* extern */
M2C_UNK func_0041A3B0();                  /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B0EA0;

void func_0055E6C0(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B0EA0;
    func_00314A9C((u8 *)arg0 + 0x80);
    func_0031508C((u8 *)var_s0 + 0x10);
    *var_s0 = &D_006B0C40;
    func_0041A3B0(var_s0);
    return;
}
