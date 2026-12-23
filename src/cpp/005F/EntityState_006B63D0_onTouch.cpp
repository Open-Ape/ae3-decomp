#include "common.h"
#include "placeholder.h"

extern "C" s32 func_0032D214(...);
extern "C" s32 EntityStateMachine_onTouch__005FCAC8(s32, s32, s32, s128) __asm__("EntityStateMachine_onTouch");

extern "C" void EntityState_006B63D0_onTouch(u8 *arg0, s32 arg1, s32 arg2, s128 arg3) {
    if (arg1 == func_0032D214()) {
        EntityStateMachine_onTouch__005FCAC8(FIELD(arg0, s32, 0x40), arg1, arg2, arg3);
    }
}
