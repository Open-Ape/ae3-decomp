#include "common.h"
#include "game/entity/DemoLauncherEntity.h"

s32 entity_existsAndIsPlayer();

void DemoLauncherEntity_onTouch(DemoLauncherEntity *self, s32 arg1, s32 arg2, s32 arg3) {
    if (self->hasName != 0 && entity_existsAndIsPlayer(arg1) != 0) {
        self->touched = 1;
        *(s32 *)&self->toucher = arg1;
        self->toucherShape = arg3;
    }
}
