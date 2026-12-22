#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00288798();                            /* extern */
M2C_UNK func_002C5D6C();                         /* extern */
M2C_UNK func_002D2C3C();                            /* extern */
M2C_UNK func_002D2D18();                            /* extern */
s32 func_002D2D74();                                /* extern */
M2C_UNK func_002D3DA4();                            /* extern */
M2C_UNK func_002D3DD8();                            /* extern */
s32 func_002D3DEC();                                /* extern */
void *func_002EB3C4();                                /* extern */

s32 func_0054408C(void *arg0) {
    s32 temp_t6;

    temp_t6 = M2C_FIELD(arg0, s32 *, 0x14);
    if (temp_t6 == 0) {
        func_002D3DA4();
        goto block_2;
    }
    if (temp_t6 == 1) {
        if (func_002D3DEC() != 0) {
            func_002D3DD8();
            func_002D2C3C();
block_2:
            M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + 1);
        }
        func_002C5D6C(M2C_FIELD(arg0, s32 *, 8));
        func_00288798();
        return 0;
    }
    if (temp_t6 == 2) {
        if (func_002D2D74() != 0) {
            func_002D2D18();
            return func_002EB3C4();
        }
        func_002C5D6C(M2C_FIELD(arg0, s32 *, 8));
        func_00288798();
        return 0;
    }
    func_002C5D6C(M2C_FIELD(arg0, s32 *, 8));
    func_00288798();
    return 0;
}
