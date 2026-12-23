#include "common.h"
#include "m2c_macros.h"

s32 MessagePipe_takeText(void *, M2C_UNK *);
extern M2C_UNK D_0071AD00;
extern M2C_UNK D_0071AD10;

void func_005F6524(void *arg0) {
    void *temp_s0;

    temp_s0 = arg0 + 0x40C;
    if (MessagePipe_takeText(temp_s0, &D_0071AD00) != 0) {
        M2C_FIELD(arg0, s8 *, 0x5BC) = 0;
    } else if (MessagePipe_takeText(temp_s0, &D_0071AD10) != 0) {
        M2C_FIELD(arg0, s8 *, 0x5BC) = 1;
    }
}
