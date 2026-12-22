#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036806C();                 /* extern */
M2C_UNK func_00368C94();                 /* extern */
extern void *D_006981AC;
extern s32 D_006981D0;

void func_0036825C(u32 arg0) {
    u8 sp[0x20];
    if (arg0 < 4U) {
        M2C_FIELD(D_006981AC, u32 *, 0) = arg0;
        func_0036806C(sp, arg0);
        func_00368C94(D_006981D0, sp);
        { s32 *p = D_006981AC; s32 *q = p + p[0]; p[5] = q[1]; }
    }
}
