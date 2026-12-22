#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0035AB88();           /* extern */
M2C_UNK func_0050C934();              /* extern */

s32 func_0025645C(s32 *arg0) {
    u8 sp[0x20];
    func_0035AB88(sp);
    return func_0050C934(*arg0, sp);
}
