#include "common.h"
#include "m2c_macros.h"

M2C_UNK EffectHandle_remove(s32);
struct Name;

void monkeyBody_endLamp(s32 *arg0) {
    EffectHandle_remove(*arg0 + 0xD6);
}
