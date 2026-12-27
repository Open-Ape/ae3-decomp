#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityOwnedEffectList_preDraw(s32);

void VSnow_onPreDraw(s32 arg0) {
    EntityOwnedEffectList_preDraw(arg0 + 0x44);
}
