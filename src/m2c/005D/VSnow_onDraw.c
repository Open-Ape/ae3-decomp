#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityOwnedEffectList_draw(s32);

void VSnow_onDraw(s32 arg0) {
    EntityOwnedEffectList_draw(arg0 + 0x44);
}
