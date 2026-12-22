#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
M2C_UNK func_0023C194();        /* extern */
M2C_UNK func_0035AB88();           /* extern */

s32 func_0010F378(void *arg0) {
    u8 sp[0x20];
    s32 temp_s0;

    temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x1C), s32 *, 0xFC);
    func_0035AB88(sp);
    return func_0023C194(temp_s0, sp, 0);
}
