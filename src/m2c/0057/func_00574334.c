#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
M2C_UNK func_00315C40();                      /* extern */
extern M2C_UNK D_006B0C40;
extern M2C_UNK D_006B1580;

void func_00574334(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006B1580;
    func_00315C40((u8 *)arg0 + 0x30);
    *var_s0 = &D_006B0C40;
    return;
}
