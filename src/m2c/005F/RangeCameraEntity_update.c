#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_update(s32);
M2C_UNK Timer_advance(void *, f32);
M2C_UNK func_005F9078(void *);

void RangeCameraEntity_update(void *arg0) {
    Timer_advance(arg0 + 0x10A4, 1.0f);
    if (M2C_FIELD(arg0, u8 *, 0x10A0) == 0) {
        EntityStateMachine_update(M2C_FIELD(arg0, s32 *, 0xF8C));
    }
    if (M2C_FIELD(arg0, u8 *, 0x10A0) == 1) {
        EntityStateMachine_update(M2C_FIELD(arg0, s32 *, 0x10A8));
    }
    func_005F9078(arg0);
}
