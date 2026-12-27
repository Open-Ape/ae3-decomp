#include "common.h"
#include "game/enemies/enemy_MonkeyUfo.h"

struct O { virtual s32 f0(); };
struct E { u8 b[12]; };

extern "C" {
extern E D_006D5220[];
s32 enemy_MonkeyUfo_getTargetDistanceBand(enemy_MonkeyUfo *);
s32 sufo_pickByWeight(E *, s32);

/* Draws one of three attacks by weights for the distance, but always takes the laser if its paralyzer has caught the
 * player and the player is in state 28. */
s32 enemy_MonkeyUfo_chooseAttack(enemy_MonkeyUfo *p)
{
    s32 r = sufo_pickByWeight(&D_006D5220[enemy_MonkeyUfo_getTargetDistanceBand(p)], 3);
    if (((O *)p->unknown_6E0)->f0() == 28 && p->flag199C) {
        r = 3;
    }
    return r;
}
}
