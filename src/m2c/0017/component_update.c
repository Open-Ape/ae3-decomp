#include "game/enemies/GroundBehavior.h"
void Zenmai_update(void *);
void enemy_Drill_update(void *);
void enemy_Scope_update(void *);
void enemy_Punch_update(void *);
void enemy_Propel_update(void *);
void enemy_Flame_update(void *);

/* Runs the windup key and other component updates after the current state's update. */
void GroundBehavior_updateComponents(GroundBehavior *p)
{
    int i;
    Zenmai_update((char *)p->actor + 0x610);
    for (i = 0; i < 2; i++)
        enemy_Drill_update((char *)p->actor + i * 0x1C + 0x6E0);
    enemy_Scope_update((char *)p->actor + 0x720);
    enemy_Punch_update((char *)p->actor + 0x780);
    for (i = 0; i < 3; i++)
        enemy_Propel_update((char *)p->actor + i * 0x60 + 0x790);
    enemy_Flame_update((char *)p->actor + 0x8B0);
    /* The EE caller returns here instead of tail-calling the final update. */
    __asm__ volatile("" ::: "memory");
}
