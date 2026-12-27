#include "common.h"
#include "m2c_macros.h"

M2C_UNK Costume_applyMenu(s32);

void PlayerBody_closeGadgetSelect(void *arg0) {
    Costume_applyMenu(M2C_FIELD(arg0, s32 *, 4));
}
