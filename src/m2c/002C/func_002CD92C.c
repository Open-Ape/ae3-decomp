#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038D9CC(M2C_UNK **, M2C_UNK);         /* extern */
M2C_UNK func_0038F028(M2C_UNK **, s32, f32);        /* extern */

void func_002CD92C(void *arg0) {
    s32 temp_t7;

    func_0038F028(M2C_FIELD(arg0, M2C_UNK ***, 0x280), M2C_FIELD(arg0, s32 *, 0x214), (f32) M2C_FIELD(arg0, s32 *, 0x21C));
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x21C) + 1;
    M2C_FIELD(arg0, s32 *, 0x21C) = temp_t7;
    if (M2C_FIELD(arg0, s32 *, 0x218) < temp_t7) {
        M2C_FIELD(arg0, s32 *, 0x21C) = 0;
    }
    func_0038D9CC(M2C_FIELD(arg0, M2C_UNK ***, 0x280), 8);
}
