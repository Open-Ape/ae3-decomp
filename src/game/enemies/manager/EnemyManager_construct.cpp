/*
 * The constructor of the manager of enemies (../manager.cpp), which EnemyEntity_create calls for the type "manager". The manager is on and has no
 * points, no profile and no switch yet; the options and initialize give it the rest.
 *
 * matching device: compiled with -O2 and -fno-strict-aliasing, for the order of the first stores.
 */
#include "game/enemies/puppet.h"
#include "game/enemies/manager.h"

extern "C" {
void Octaword_fromText(simd::Octaword *out, const char *text);
extern u8 EnemyManagerInterface_vtable[];

void EnemyManager_construct(EnemyManager *manager)
{
    /* matching device: the object in s0 from the start, beside the argument. */
    register EnemyManager *self asm("s0") = manager;
    asm("" : "+r"(self));
    /* matching device: one register for the four numbers. */
    register s32 none asm("t6") = -1;
    *(void **)&manager->interface = EnemyManagerInterface_vtable;
    asm volatile("");
    /* matching device: 0 for the text between the last number and the others. */
    register const char *empty asm("a1");
    asm volatile("sh %2,%1; move %0,$0" : "=r"(empty), "=m"(self->requestWarp.core[1]) : "r"(none));
    self->requestWarp.ring[1] = none;
    self->requestWarp.core[0] = none;
    self->requestWarp.ring[0] = none;
    self->entity = 0;
    self->profile = 0;
    self->interface.manager = self;
    self->requestWarp.state = WARP_OFF;
    self->requestWarp.scale = 0;
    self->requestWarp.timer = 0;
    self->requestWarp.openTime = 0;
    self->requestWarp.unknown_20 = 0;
    Octaword_fromText(&manager->enemyType, empty);
    Octaword_fromText(&self->triggerName, 0);
    self->livingMaximum = 1;
    self->enabled = true;
    self->pointTag = 0;
    self->trigger = 0;
    self->chosenPoint = -1;
    asm volatile("" ::: "memory");  /* matching device: the next store stays behind the last one. */
    self->createdCount = 0;
}
}
