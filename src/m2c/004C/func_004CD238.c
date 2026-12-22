#include "common.h"
#include "m2c_macros.h"

u32 *func_00101584();                    /* extern */
u32 *func_0044E280();                            /* extern */

void func_004CD238(s32 arg0, s32 *arg1) {
    u8 *v;
    s32 *p;

    v = (u8 *)func_00101584(0x24U);
    if (v == NULL) {
        v = (u8 *)func_0044E280(0x24U);
    }
    p = (s32 *)(v + 0x10);
    if (p != NULL) {
        M2C_FIELD(v, s32 *, 0x10) = arg1[0];
        M2C_FIELD(v, s32 *, 0x14) = arg1[1];
        M2C_FIELD(v, s32 *, 0x18) = arg1[2];
        M2C_FIELD(v, s32 *, 0x1C) = arg1[3];
        M2C_FIELD(v, s32 *, 0x20) = arg1[4];
    }
}
