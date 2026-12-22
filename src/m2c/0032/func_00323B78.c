#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002B81CC();                /* extern */
M2C_UNK func_003238F0();            /* extern */
s32 func_00323908();                     /* extern */
s32 func_0032392C();                          /* extern */
s32 func_00323B0C();                                /* extern */
extern s32 D_006A331C;

void func_00323B78(void *arg0) {
    s32 s4;
    s32 cur;
    s32 curv;
    s32 i;
    s32 v;

    s4 = D_006A331C;
    if (func_00323B0C() == 0) {
        return;
    }
    cur = func_0032392C(arg0);
    curv = func_00323908(arg0, cur);
    for (i = 0; i < 4; i++) {
        v = func_00323908(arg0, i);
        if (cur != i && curv == v) {
            func_003238F0(arg0, i, M2C_FIELD(arg0, s32 *, 0x14));
            func_003238F0(arg0, cur, curv);
            break;
        }
    }
    func_002B81CC(s4, 0);
}
