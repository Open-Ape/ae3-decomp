#include "common.h"
#include "m2c_macros.h"

void mgsCamera_ignoreObject(s32);
void mgsPlayer_setCollisionFilter(s32);
void mgsStage_setMusic(void *);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_006F9990;

/* Starts the fight against the power loader: collision tests of player and camera leave it out, and the boss music
 * begins. */
void mgsBoss_beginPowerLoader(s32 arg0, void *arg1) {
    u8 sp[32];
    mgsPlayer_setCollisionFilter(arg0);
    mgsCamera_ignoreObject(arg0);
    M2C_FIELD(arg1, f32 *, 0x20) = 0.2f;
    Octaword_fromText(sp, &D_006F9990);
    mgsStage_setMusic(sp);
}
