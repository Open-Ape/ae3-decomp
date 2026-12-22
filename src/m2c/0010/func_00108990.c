#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020BD78(M2C_UNK *, M2C_UNK, f32);     /* extern */
M2C_UNK func_0035AB88(M2C_UNK *, M2C_UNK *);        /* extern */

void func_00108990(M2C_UNK *arg0, f32 fparg0) {
    u8 sp[0x20];
    func_0035AB88(sp, arg0);
    func_0020BD78(sp, 0, fparg0);
}
