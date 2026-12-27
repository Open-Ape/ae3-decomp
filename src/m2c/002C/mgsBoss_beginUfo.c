#include "common.h"
#include "m2c_macros.h"

void mgsStage_setMusic(void *);
void Octaword_fromText(void *, void *);
extern M2C_UNK D_006F9990;

/* Starts the fight against the flying saucer with the boss music; the normal camera stays. */
void mgsBoss_beginUfo(s32 arg0, void *arg1) {
    u8 sp[32];
    M2C_FIELD(arg1, f32 *, 0x20) = 0.2f;
    Octaword_fromText(sp, &D_006F9990);
    mgsStage_setMusic(sp);
}
