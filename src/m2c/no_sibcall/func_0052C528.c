#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00252B8C(s32, M2C_UNK *);              /* extern */
s32 func_00252E1C();                                /* extern */
M2C_UNK func_0029B120();                            /* extern */
M2C_UNK func_00339230(s32);                         /* extern */
s32 func_00545614(void *arg0);                      /* static */
extern s32 D_006499AC;
extern M2C_UNK D_006F1728;

void func_0052C528(void *arg0) {
    func_0029B120();
    func_00252B8C(func_00252E1C(), &D_006F1728);
    M2C_FIELD(arg0, s32 *, 0x1F0) = 0;
    if ((M2C_FIELD(arg0, s32 *, 0x1F4) == 5) && (M2C_FIELD(arg0, s32 *, 0x1FC) >= 0)) {
        func_00339230(D_006499AC);
    }
}
