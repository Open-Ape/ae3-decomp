#include "common.h"
#include "placeholder.h"

extern "C" s32 getGenie(...);
extern "C" s32 EntityStateMachine_onTouch__005FCAC8(s32, s32, s32, s128) __asm__("EntityStateMachine_onTouch");

/* Passes a touch on to the inner state of the jar, but only if it was the genie who touched it. */
extern "C" void State_majin_jar_onTouch(u8 *arg0, s32 arg1, s32 arg2, s128 arg3) {
    if (arg1 == getGenie()) {
        EntityStateMachine_onTouch__005FCAC8(FIELD(arg0, s32, 0x40), arg1, arg2, arg3);
    }
}
