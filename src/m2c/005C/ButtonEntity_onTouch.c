#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ButtonEntity.h"

extern M2C_UNK (*ButtonTrigger_vtable)(void *, M2C_UNK);

void ButtonEntity_onTouch(ButtonEntity *self) {
    self->touched = 1;
}
