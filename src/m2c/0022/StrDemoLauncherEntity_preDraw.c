#include "common.h"
#include "game/entity/StrDemoLauncherEntity.h"

void StrDemoLauncherEntity_preDraw(StrDemoLauncherEntity *self) {
    self->triggered = (u8) self->triggerNext;
}
