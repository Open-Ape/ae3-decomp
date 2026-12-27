#include "common.h"
#include "game/enemies/Elephant.h"

static inline void Set(f32 &d, f32 v) { d = v; }

/* Suppresses hit reactions while dormant and starts a four-second wake timer only if the elephant is active. */
extern "C" s32 Elephant_enterDormant(Elephant *p)
{
    Set(p->timer, p->flag6DC ? 4.0f : 0.0f);
    p->flag6DD = true;
    return 0;
}
