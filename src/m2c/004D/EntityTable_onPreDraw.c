#include "common.h"
#include "m2c_macros.h"
#include "game/objects/EntityTable.h"

M2C_UNK EntityTable_preDraw(s32);

void EntityTable_onPreDraw(EntityTable *self) {
    EntityTable_preDraw(self->unknown_4);
}
