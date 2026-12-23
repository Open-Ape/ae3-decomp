#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_interact(s32);

void DropableEntity_interact(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x410);
    if (temp_t7 != 0) {
        EntityStateMachine_interact(temp_t7);
    }
}
