#include "common.h"
#include "m2c_macros.h"

void func_001E0D74(s32, void *, void *);
s32 func_001E11E8();             /* extern */
s32 func_003704E8();                             /* extern */
extern M2C_UNK D_00717718;
extern M2C_UNK D_00717720;

s32 func_005D1E88(void *arg0) {
    s128 *var_s0;

    var_s0 = (void *)((u8 *)arg0 + 0x50);
    s32 t = func_003704E8(func_001E11E8(&D_00717718));
    func_001E0D74(t, &D_00717720, var_s0);
    return 1;
}
