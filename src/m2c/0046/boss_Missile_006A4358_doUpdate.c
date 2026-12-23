#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0046111C();

void boss_Missile_006A4358_doUpdate(void *arg0) {
    switch (M2C_FIELD(arg0, s32 *, 0x58)) {
    case 0:
        break;
    case 1:
        func_0046111C(arg0);
        break;
    }
}
