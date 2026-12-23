#include "common.h"
#include "placeholder.h"

extern "C" int getPlayer(void);
extern "C" s32 func_0032D214(...);
extern "C" s32 EntityStateMachine_onTouch(s32, s32, s32, s128);

extern "C" void State_majin_stage_onTouch(u8 *arg0, s32 arg1, s32 arg2, s128 arg3) {
    getPlayer();
    s32 r = func_0032D214();
    if ((r ^ arg1) == 0) {
        EntityStateMachine_onTouch(FIELD(arg0, s32, 0x40), arg1, arg2, arg3);
    }
}
