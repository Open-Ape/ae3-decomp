#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_006B3D98)(M2C_UNK **, M2C_UNK);

void func_005A3D40(s32 *arg0, void (***arg1)(void *, s32)) {
    u32 i;

    for (i = 0; i < 2U; i++) {
        s32 t = arg0[i];
        if (t != 0) {
            (**arg1)(arg1, t);
        }
    }
}
