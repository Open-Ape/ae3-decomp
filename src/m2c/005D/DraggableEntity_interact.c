#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_interact();
f32 func_005D64BC();

void DraggableEntity_interact(void *arg0) {
    EntityStateMachine_interact(M2C_FIELD(arg0, s32 *, 0x264));
    if (M2C_FIELD(arg0, s32 *, 0x330) == 1) {
        M2C_FIELD(arg0, f32 *, 0x334) = func_005D64BC(arg0);
    }
    func_005D64BC(arg0);
}
