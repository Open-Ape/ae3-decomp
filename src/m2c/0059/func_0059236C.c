#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00323A38(void *, M2C_UNK);             /* extern */
M2C_UNK func_00329F20(void *, M2C_UNK);             /* extern */
s32 func_00350B0C(M2C_UNK);                         /* extern */

void func_0059236C(void *arg0) {
    func_00323A38(M2C_FIELD(arg0, void **, 0x38), 0);
    if (func_00350B0C(1) != 0) {
        func_00329F20(M2C_FIELD(arg0, void **, 0x38), 1);
    }
}
