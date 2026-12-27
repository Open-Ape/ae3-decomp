#include "common.h"
#include "m2c_macros.h"

s32 FilmList_isSetUnlocked();
s32 Random_int();
void (**filmSave_getInstance(M2C_UNK))();
extern M2C_UNK gameRandom;
extern M2C_UNK *D_006A5AAC;

/* Number of a random film set that the player has unlocked; used as the set of a new film. 0 if none is found. */
s32 studioKeeper_pickRandomSet(void *self) {
    s32 r;
    s32 i = 0;

    do {
        r = Random_int(&gameRandom, 0, 0x14);
        if (!(i++ < 0x78)) {
            r = 0;
            break;
        }
    } while (FilmList_isSetUnlocked(D_006A5AAC, r) == 0);
    return r;
}
