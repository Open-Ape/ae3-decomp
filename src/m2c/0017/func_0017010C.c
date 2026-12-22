#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00170F80(s32);                         /* extern */
M2C_UNK func_001728F8(void *, M2C_UNK);             /* extern */

void func_0017010C(void *arg0) {
    func_00170F80(M2C_FIELD(arg0, void **, 4) + 0x10);
    func_001728F8(M2C_FIELD(arg0, void **, 4), 9);
}
