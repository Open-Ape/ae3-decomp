#include "common.h"
#include "m2c_macros.h"

s32 Task_getStep(s32);
M2C_UNK Task_nextStep(s32);
M2C_UNK ApeFistChar_updateModel(void *);
M2C_UNK ApeFistChar_startMotionLooped(void *, M2C_UNK *);
M2C_UNK ApeFistChar_move(void *);
M2C_UNK ApeFistChar_changeState(void *, M2C_UNK, s32);
s32 (***playerCamera_findInterface())(M2C_UNK);
extern M2C_UNK D_00693F30;

/* State 1: the fighter stands in its fighting pose and accepts every other request. */
void ApeFistChar_runStandState(void *arg0, s32 arg1) {
    if (Task_getStep(arg1) == 0) {
        ApeFistChar_startMotionLooped(arg0, &D_00693F30);
        Task_nextStep(arg1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x2A8) == 1) {
        M2C_FIELD(arg0, s32 *, 0x2A8) = 0;
    } else {
        ApeFistChar_changeState(arg0, -1, arg1);
    }
    ApeFistChar_move(arg0);
    ApeFistChar_updateModel(arg0);
}
