#include "common.h"
#include "game/entity/MGSGeneratorEntity.h"

s32 isPlayer(s32);

void MGSGeneratorEntity_onTouch(MGSGeneratorEntity *self, s32 arg1, s32 arg2, s32 arg3) {
    if (isPlayer(arg1) != 0) {
        self->areas.touched = arg3;
    }
}
