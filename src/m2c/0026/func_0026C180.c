#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0();                       /* extern */
M2C_UNK func_00515FE0();                       /* extern */
M2C_UNK func_00516044();
M2C_UNK func_00516054();                         /* extern */

void func_0026C180(void *arg0) {
    s32 **p;

    p = M2C_FIELD(arg0, s32 ***, 0x64);
    if (p != NULL) {
        func_00516054((u8 *)p + 0xC);
        { s32 *a = p[0]; func_00516044(a, p[1], 0); }
        func_00515FE0(p);
        func_0041A3B0(p);
    }
    M2C_FIELD(arg0, s32 ***, 0x64) = NULL;
}
