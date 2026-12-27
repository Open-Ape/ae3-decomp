#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DemoLauncherEntity.h"

M2C_UNK EntityStateMachine_update(s32);

void DemoLauncherEntity_update(DemoLauncherEntity *self) {
    EntityStateMachine_update((s32)self->states);
}
