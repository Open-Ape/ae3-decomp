#include "common.h"
#include "m2c_macros.h"
#include "game/objects/EntityTable.h"

M2C_UNK EntityTable_update(s32);
extern u8 D_00635548;

void EntityTable_onUpdate(EntityTable *self) {
    if (D_00635548 == 0) {
        EntityTable_update(self->unknown_4);
    }
}
