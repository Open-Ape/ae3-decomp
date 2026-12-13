#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020BC3C(s32, M2C_UNK, f32);           /* extern */
void **func_0032161C();                             /* extern */
s32 func_003216BC();                                /* extern */

void func_00108A08(f32 fparg0) {
    f32 var_f20;
    void **temp_v0;

    var_f20 = fparg0;
    temp_v0 = func_0032161C();
    M2C_FIELD(*temp_v0, void (**)(void **), 0x18)(temp_v0);
    func_0020BC3C(func_003216BC(), 0, var_f20);
}
