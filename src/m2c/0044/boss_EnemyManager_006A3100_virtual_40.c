#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_assign();
s32 EntityHandle_isValid();

void boss_EnemyManager_006A3100_virtual_40(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    u8 *p;

    p = (u8 *)arg0 + 0x188;
    i = 0xF;
    do {
        if (EntityHandle_isValid(p) == 0) {
            EntityHandle_assign(p, arg2);
            return;
        }
        i--;
        p += 8;
    } while (i >= 0);
}
