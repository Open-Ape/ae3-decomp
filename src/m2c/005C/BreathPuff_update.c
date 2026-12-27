#include "common.h"
#include "game/objects/BreathPuff.h"

void EntityStateMachine_update(void *);

/* Moves one puff on by a frame: counts it and runs its present state. */
void BreathPuff_update(BreathPuff *self) {
    s32 v = self->count + 1;
    self->count = v;
    EntityStateMachine_update(self->manager);
    return;
}
