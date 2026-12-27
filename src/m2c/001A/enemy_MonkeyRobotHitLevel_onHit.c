#include "common.h"

typedef struct { int id; u8 *target; void *owner; f32 time, total; } Event;
s32 isSlingshot(void *);
void enemy_Flash_begin(void *, f32);
int enemy_ActionMachine_dispatch(void *, int);

/* Flashes more briefly for slingshot hits, adds half the hit strength during an open window and resets the window to
 * half a second. */
int enemy_MonkeyRobotHitLevel_onHit(Event *e)
{
    *(s32 *)(e->target + 0x6BC) = 0;
    f32 rate = isSlingshot(e->owner) ? 0.35f : 0.5f;
    enemy_Flash_begin(e->target + 0x69C, rate);
    enemy_ActionMachine_dispatch(e->target + 0x6C0, 3);
    if (e->time > 0)
        e->total += *(f32 *)(e->target + 0x380) * 0.5f;
    e->time = 0.5f;
    return 0;
}
