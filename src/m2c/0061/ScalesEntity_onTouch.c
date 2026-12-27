#include "common.h"
#include "game/entity/ScalesEntity.h"

s32 entity_existsAndIsPlayer(s32);

void ScalesEntity_onTouch(ScalesEntity *self, s32 arg1) {
    if (entity_existsAndIsPlayer(arg1) != 0) {
        self->touched = 1;
    }
}
