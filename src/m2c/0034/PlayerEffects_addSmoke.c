#include "common.h"

extern s32 gameRandom;
extern const char D_00711E10[];
f32 Random_nextFloat(void *);
s32 Random_int(void *, s32, s32);
f32 Random_float(void *, f32, f32);
void PlayerEffects_playAtJoint(void *, s16 *, s32, const char *, f32);

/* May leave a puff of smoke on a random joint during fast movement or an attack, unless the player is swimming. */
void PlayerEffects_addSmoke(u8 **self, f32 chance)
{
    if (!(*self)[0x851] && Random_nextFloat(&gameRandom) < chance) {
        s16 pair[2];
        s32 index = Random_int(&gameRandom, 0, 9) + 2;
        pair[0] = -1;
        pair[1] = -1;
        PlayerEffects_playAtJoint(*self + 0x3D0, pair, index, D_00711E10,
                      Random_float(&gameRandom, 0.3f, 0.8f));
    }
}
