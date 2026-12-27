#include "common.h"
#include "m2c_macros.h"
#include "game/objects/EntityTable.h"

M2C_UNK EntityTable_interact(s32);
extern u8 D_00635548;

void EntityTable_onInteract(EntityTable *self) {
    if (D_00635548 == 0) {
        EntityTable_interact(self->unknown_4);
    }
}
