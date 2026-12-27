#include "common.h"
#include "m2c_macros.h"

s32 Task_getStep(s32);
M2C_UNK Task_nextStep(s32);
M2C_UNK ApeFistChar_updateModel(s32);
M2C_UNK ApeFistChar_startMotionLooped(s32, M2C_UNK *);
M2C_UNK ApeFistChar_changeState(s32, s32, s32);
extern M2C_UNK D_00693F30;

/* State 0, right after the setup: the fighter holds its fighting pose without moving until any other state is requested. */
void ApeFistChar_runWaitState(s32 arg0, s32 arg1) {
    if (Task_getStep(arg1) == 0) {
        ApeFistChar_startMotionLooped(arg0, &D_00693F30);
        Task_nextStep(arg1);
    }
    ApeFistChar_changeState(arg0, -1, arg1);
    ApeFistChar_updateModel(arg0);
}
