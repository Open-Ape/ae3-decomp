#include "common.h"
#include "m2c_macros.h"

s32 MessagePipe_takeText(s32, M2C_UNK *);
extern M2C_UNK D_0071ACD8;
extern M2C_UNK D_0071ACE8;

void func_005F645C(void *arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x40C;
    if (MessagePipe_takeText(temp_s0, &D_0071ACD8) != 0) {
        M2C_FIELD(arg0, s8 *, 0x414) = 0;
    } else if (MessagePipe_takeText(temp_s0, &D_0071ACE8) != 0) {
        M2C_FIELD(arg0, s8 *, 0x414) = 1;
    }
}
