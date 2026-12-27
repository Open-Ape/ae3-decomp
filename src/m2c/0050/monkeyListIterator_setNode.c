#include "common.h"
#include "m2c_macros.h"

void monkeyListIterator_setNode(void *arg0, s32 *arg1) {
    s32 temp_t7;

    temp_t7 = *arg1;
    M2C_FIELD(arg0, s32 **, 0xC) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = temp_t7;
    M2C_FIELD(arg0, s32 *, 8) = (s32) (temp_t7 + 0x1C0);
}
