#include "common.h"
#include "m2c_macros.h"

M2C_UNK EffectHandle_remove(s32);

/* Removes the active trail effect when the swing ends or the gadget attack is destroyed. */
void Trail_destruct(s32 arg0) {
    EffectHandle_remove(arg0 + 0x44);
}
