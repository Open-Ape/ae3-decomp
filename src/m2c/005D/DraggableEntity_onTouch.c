#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DraggableEntity.h"

void **getPlayer();
M2C_UNK RequestFlag_raise();
s32 entity_existsAndIsPlayer();

void DraggableEntity_onTouch(DraggableEntity *self, s32 arg1) {
    if (entity_existsAndIsPlayer(arg1) != 0) {
        self->touched = 1;
        RequestFlag_raise(&self->f260);
        if (getPlayer() != NULL) {
            self->playerPosition = (s128) M2C_FIELD(getPlayer(), s128 *, 0x30);
        }
    }
}
