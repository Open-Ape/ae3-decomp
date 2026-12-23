#include "common.h"
#include "m2c_macros.h"

void boss_Specter_virtual_74(void *arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg0, s128 *, 0xF0) = (s128) M2C_FIELD(arg2, s128 *, 0x30);
}
