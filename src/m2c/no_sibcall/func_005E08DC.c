#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003785C8();                         /* extern */
M2C_UNK func_005DFC38();           /* extern */
void func_005CCDBC(void *arg0);                     /* static */
s8 func_005CCE74(void *arg0);                       /* static */

void func_005E08DC(void *arg0) {
    func_003785C8(M2C_FIELD(arg0, s32 *, 0x190));
    func_003785C8(M2C_FIELD(arg0, s32 *, 0x188));
    s32 b = M2C_FIELD(arg0, s32 *, 0x164);
    s32 a = M2C_FIELD(arg0, s32 *, 0x160);
    func_005DFC38(a, b, 0);
}

