#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001043E8(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_0010CD14(s32);                         /* extern */

void func_00464788(void *arg0) {
    func_0010CD14(arg0 + 0x1CC0);
    func_001043E8(M2C_FIELD(arg0, void **, 0x404), 6, 1);
}
