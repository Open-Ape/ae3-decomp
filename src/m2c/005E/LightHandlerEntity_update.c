#include "common.h"
#include "m2c_macros.h"

M2C_UNK Timer_advance(s32, f32);
M2C_UNK ValueInterface_update(s32);

void LightHandlerEntity_update(s32 arg0) {
    Timer_advance(arg0 + 0x3B0, 1.0f);
    ValueInterface_update(arg0 + 0x2B0);
}
