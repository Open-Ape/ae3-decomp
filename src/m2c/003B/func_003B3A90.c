#include "common.h"
#include "m2c_macros.h"

s32 func_003B3C58();
s32 *sceDmaGetChan(M2C_UNK);
M2C_UNK sceDmaSync(s32 *, M2C_UNK, M2C_UNK);
M2C_UNK sceDmaSend(s32 *, s32);

s32 func_003B3A90(char *arg0) {
    s32 *temp_v0;
    s32 temp_s1;

    temp_s1 = func_003B3C58(arg0);
    temp_v0 = sceDmaGetChan(1);
    *temp_v0 |= 0x40;
    sceDmaSync(temp_v0, 0, 0);
    if (temp_s1 != 0) {
        sceDmaSend(temp_v0, temp_s1);
    }
    return 0;
}
