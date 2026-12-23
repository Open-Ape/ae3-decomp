#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_preDraw(s32);
M2C_UNK func_004DBEFC(void *);

void DemoLauncherEntity_preDraw(void *arg0) {
    EntityStateMachine_preDraw(M2C_FIELD(arg0, s32 *, 0x434));
    M2C_FIELD(arg0, u8 *, 0x5C) = (u8) M2C_FIELD(arg0, u8 *, 0x6C);
    func_004DBEFC(arg0 + 0x448);
}
