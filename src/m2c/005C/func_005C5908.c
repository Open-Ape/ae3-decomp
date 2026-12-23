#include "common.h"
#include "m2c_macros.h"

void EntityStateMachine_update(void *);

void func_005C5908(void *arg0) {
    s32 v = M2C_FIELD(arg0, s32 *, 0x304) + 1;
    M2C_FIELD(arg0, s32 *, 0x304) = v;
    EntityStateMachine_update(M2C_FIELD(arg0, void **, 0xC));
    return;
}
