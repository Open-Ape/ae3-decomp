#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001116B8(s32);
M2C_UNK Entity_kill(s32);

void boss_bossBase_006A43B8_update(s32 arg0) {
    func_001116B8(arg0 + 0x60);
    Entity_kill(arg0);
}
