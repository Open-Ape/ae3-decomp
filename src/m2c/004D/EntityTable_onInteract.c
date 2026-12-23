#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityTable_interact(s32);
extern u8 D_00635548;

void EntityTable_onInteract(void *arg0) {
    if (D_00635548 == 0) {
        EntityTable_interact(M2C_FIELD(arg0, s32 *, 4));
    }
}
