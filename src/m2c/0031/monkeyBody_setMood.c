#include "common.h"
#include "m2c_macros.h"

struct Name;
M2C_UNK MonkeyBodyState_setLamp(s32, s32, s32);

void monkeyBody_setMood(void *arg0, s32 arg1) {
    if (arg1 != M2C_FIELD(arg0, s32 *, 0x38)) {
        MonkeyBodyState_setLamp(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 0x14), arg1);
        M2C_FIELD(arg0, s32 *, 0x38) = arg1;
    }
}
