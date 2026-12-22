#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001CC858();                      /* extern */
extern M2C_UNK D_006AEEE0;
extern M2C_UNK D_006AF010;

void func_00504898(M2C_UNK **arg0) {
    M2C_UNK **var_s0;

    var_s0 = arg0;
    *var_s0 = &D_006AEEE0;
    func_001CC858((u8 *)arg0 + 0xC);
    *var_s0 = &D_006AF010;
    return;
}
