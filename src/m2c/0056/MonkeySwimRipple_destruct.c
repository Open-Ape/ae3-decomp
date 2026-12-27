#include "common.h"
#include "m2c_macros.h"

M2C_UNK EffectHandle_remove(s32);

/* Removes the ripple on the water around a swimming monkey together with its body. */
void MonkeySwimRipple_destruct(s32 arg0) {
    EffectHandle_remove(arg0 + 4);
}
