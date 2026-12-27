#include "common.h"
#include "m2c_macros.h"

s32 Task_getStep(void *);
void Task_nextStep(void *);
M2C_UNK ApeFistChar_startMotionLooped(s32, void *);
M2C_UNK ApeFistChar_move(void *);
M2C_UNK ApeFistChar_changeState(s32, s32, s32);
M2C_UNK ApeFistChar_updateModel(void *);
extern M2C_UNK D_00693FF0;

/* State 2: the fighter moves slowly forward (variant 0) or back (variant 1) in its fighting pose, as long as the same
 * request comes again. */
void ApeFistChar_runWalkState(void *arg0, void *arg1) {
    if (Task_getStep(arg1) == 0) {
        ApeFistChar_startMotionLooped((s32) arg0, (M2C_FIELD(arg0, s32 *, 0x2A4) * 48) + &D_00693FF0);
        Task_nextStep(arg1);
    }
    if (M2C_FIELD(arg0, s32 *, 0x2A8) == 2) {
        if (M2C_FIELD(arg0, s32 *, 0x2AC) == M2C_FIELD(arg0, s32 *, 0x2A4)) {
            M2C_FIELD(arg0, s32 *, 0x2A8) = 0;
        } else {
            goto block_8;
        }
    } else {
block_8:
        ApeFistChar_changeState((s32) arg0, -1, (s32) arg1);
    }
    ApeFistChar_move(arg0);
    ApeFistChar_updateModel(arg0);
}
