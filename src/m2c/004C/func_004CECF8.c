#include "common.h"
#include "m2c_macros.h"

u32 *func_0044E280();                            /* extern */
u32 *func_00101584(u32);                                   /* extern */

void func_004CECF8(s32 arg0, s32 *arg1) {
    u8 *v;
    s32 *p;

    v = (u8 *)func_00101584(0x18U);
    if (v == NULL) {
        v = (u8 *)func_0044E280(0x18U);
    }
    p = (s32 *)(v + 0x10);
    if (p != NULL) {
        M2C_FIELD(v, s32 *, 0x10) = arg1[0];
        M2C_FIELD(v, s32 *, 0x14) = arg1[1];
    }
}
