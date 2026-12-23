#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_preDraw();
M2C_UNK func_005DFC38();

void HugeSpecterEntity_preDraw(void *arg0) {
    EntityStateMachine_preDraw(M2C_FIELD(arg0, s32 *, 0x190));
    EntityStateMachine_preDraw(M2C_FIELD(arg0, s32 *, 0x188));
    s32 b = M2C_FIELD(arg0, s32 *, 0x164);
    s32 a = M2C_FIELD(arg0, s32 *, 0x160);
    func_005DFC38(a, b, 0);
}

