#include "common.h"

typedef struct { int id; u8 *target; void *owner; f32 time, total; } Event;
s32 isSlingshot(void *);
void enemy_Flash_begin(void *, f32);
int enemy_ActionMachine_dispatch(void *, int);

/* Flashes for 0.35 seconds on a slingshot hit or 0.5 seconds otherwise and adds half the damage if the previous hit
 * window is still open. */
int ElephantHitLevel_onHit(Event *e)
{
    *(s32 *)(e->target + 0x56C) = 0;
    enemy_Flash_begin(e->target + 0x54C, isSlingshot(e->owner) ? 0.35f : 0.5f);
    enemy_ActionMachine_dispatch(e->target + 0x570, 3);
    if (e->time > 0)
        e->total += *(f32 *)(e->target + 0x340) * 0.5f;
    e->time = 0.5f;
    return 0;
}
