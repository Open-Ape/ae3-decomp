#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DemoLauncherEntity.h"

M2C_UNK EntityStateMachine_preDraw(s32);
M2C_UNK DemoFilmStrip_update(void *);

void DemoLauncherEntity_preDraw(DemoLauncherEntity *self) {
    EntityStateMachine_preDraw(*(s32 *)&self->states);
    *(u8 *)&self->triggered = (u8) *(u8 *)&self->triggerNext;
    DemoFilmStrip_update(&self->f448);
}
