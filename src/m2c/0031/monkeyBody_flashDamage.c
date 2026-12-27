#include "common.h"
#include "m2c_macros.h"

s32 colorFlash_getDamageKeys();
M2C_UNK boss_ColorFlash_start(s32, s32, f32, f32);

/* Lets a monkey flash red and white for a moment; called when a monkey in armour is hit. */
void monkeyBody_flashDamage(s32 *arg0) {
    s32 temp_s0;

    temp_s0 = *arg0;
#ifdef VERSION_SCPS_15096
    boss_ColorFlash_start(temp_s0 + 0xE0, colorFlash_getDamageKeys(), 1.0f, 1.0f);
#else
    boss_ColorFlash_start(temp_s0 + 0xF0, colorFlash_getDamageKeys(), 1.0f, 1.0f);
#endif
}
