#include "common.h"
#include "m2c_macros.h"

s32 func_002368C0();                                /* extern */
f32 func_002ABCB4(s32);                             /* extern */
M2C_UNK func_0038D9CC(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_0038DBF8(M2C_UNK **, M2C_UNK, f32);    /* extern */
f32 func_0038DDF0(M2C_UNK **, M2C_UNK);             /* extern */
M2C_UNK func_0038EFC8(M2C_UNK **, f32);             /* extern */
extern s32 D_006A3318;

void func_002B33AC(void *arg0) {
    f32 temp_f20;

    if (func_002368C0() != 0) {
        func_0038D9CC(M2C_FIELD(arg0, M2C_UNK ***, 0), 8);
        func_0038EFC8(M2C_FIELD(arg0, M2C_UNK ***, 0), M2C_FIELD(arg0, f32 *, 8));
        temp_f20 = func_0038DDF0(M2C_FIELD(arg0, M2C_UNK ***, 0), 0);
        func_0038DBF8(M2C_FIELD(arg0, M2C_UNK ***, 0), 0, func_002ABCB4(D_006A3318) * temp_f20);
    }
}
