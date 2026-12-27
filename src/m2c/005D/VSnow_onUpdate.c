#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityOwnedEffectList_update(void *);

void VSnow_onUpdate(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x40) = (s32) (M2C_FIELD(arg0, s32 *, 0x40) + 1);
    EntityOwnedEffectList_update(arg0 + 0x44);
}
