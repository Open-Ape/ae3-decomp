#include "common.h"
#include "m2c_macros.h"

M2C_UNK monkeyBody_setHold(void **, s128, void *);

void monkey_MonkeyPart_setHold(void *arg0, s128 arg1, void *arg2) {
    monkeyBody_setHold(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x60), arg1, arg2);
}
