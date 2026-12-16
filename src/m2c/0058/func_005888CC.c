#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

void func_003494F4();
extern s128 D_0070AA80;

s32 func_005888CC(void *arg0, void *arg1, s32 arg2, void *arg3, s32 *arg4) {

    if (EQ128((s128) M2C_FIELD(M2C_FIELD(arg0, void **, 0x24), s128 *, 0x10), (s128) D_0070AA80) != 0) {
        if (arg1 != NULL) {
            if (M2C_FIELD(arg1, s32 *, 0x48) == 7) {
                s128 a = M2C_FIELD(arg3, s128 *, 0);
                s128 b = M2C_FIELD(arg3, s128 *, 0x10);
                func_003494F4(M2C_FIELD(M2C_FIELD(arg0, void **, 0x38), s32 *, 4) + 0x3D0, b, a);
                *arg4 = 3;
                return 1;
            }
        }
    }
    return 0;
}
