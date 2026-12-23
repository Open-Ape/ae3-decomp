#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0010CD14(s32);

void boss_Yellow_virtual_6C(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0x58) != 0xC) {
        func_0010CD14(arg0 + 0x1DF0);
    }
}
