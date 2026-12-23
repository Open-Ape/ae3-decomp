#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_preDraw(s32);
M2C_UNK func_0038A42C(void *);

void ControllerEntity_preDraw(void *arg0) {
    M2C_FIELD(arg0, u8 *, 0x5C) = (u8) M2C_FIELD(arg0, u8 *, 0x6C);
    EntityStateMachine_preDraw(M2C_FIELD(arg0, s32 *, 0x70));
    func_0038A42C(arg0 + 0x100);
}
