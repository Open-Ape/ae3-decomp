#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002211BC();                      /* extern */

void func_004E8DB8(void *arg0) {
    s32 i;

    M2C_FIELD(arg0, s128 *, 0x30) = M2C_FIELD(arg0, s128 *, 0x70);
    for (i = 0; i < M2C_FIELD(arg0, s32 *, 0x58); i++) {
        u8 *e = M2C_FIELD(arg0, u8 **, 0x5C) + (i << 7);
        if (M2C_FIELD(e, s32 *, 0x60) != 0) {
            func_002211BC(e);
        }
    }
}
