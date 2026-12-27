#include "common.h"
#include "placeholder.h"

extern "C" s32 EntityStateMachine_onTouch__005FCEB8(s32, s32, s32, s128) __asm__("EntityStateMachine_onTouch");
extern "C" s32 entity_existsAndIsPlayer(s32);

extern "C" void State_eaves_onTouch(u8 *arg0, s32 arg1, s32 arg2, s128 arg3) {
    if (entity_existsAndIsPlayer(arg1) != 0) {
        EntityStateMachine_onTouch__005FCEB8(FIELD(arg0, s32, 0x48), arg1, arg2, arg3);
    }
}
