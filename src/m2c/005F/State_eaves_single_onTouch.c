#include "common.h"
#include "m2c_macros.h"

void EntityStateMachine_onTouch(void **, s32, s32, s128);

void State_eaves_single_onTouch(void *arg0, s32 key, s32 id, s128 pos) {
    EntityStateMachine_onTouch(M2C_FIELD(arg0, void ***, 0x48), key, id, pos);
}
