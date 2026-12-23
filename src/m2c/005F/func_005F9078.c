#include "common.h"
#include "m2c_macros.h"

s32 MessagePipe_takeText(s32, M2C_UNK *);
extern M2C_UNK D_0071AF60;
extern M2C_UNK D_0071AF68;

void func_005F9078(void *arg0) {
    s32 temp_s0;

    temp_s0 = arg0 + 0x10D4;
    if (MessagePipe_takeText(temp_s0, &D_0071AF60) != 0) {
        M2C_FIELD(arg0, s8 *, 0x10DC) = 1;
    } else if (MessagePipe_takeText(temp_s0, &D_0071AF68) != 0) {
        M2C_FIELD(arg0, s8 *, 0x10DC) = 0;
    }
}
