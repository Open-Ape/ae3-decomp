#include "common.h"

extern "C" s32 droppedGadget_getSlot(s32);
extern "C" s32 PlayerBody_dropGadget(s32, s32, s128, s32);

extern "C" s32 PlayerBody_putGadgetDown(s32 arg0, s32 arg1, s128 arg2) {
    s32 var_15;

    if ((droppedGadget_getSlot(arg1) == -1) || (var_15 = 1, (PlayerBody_dropGadget(arg0, arg1, arg2, 1) == 0))) {
        var_15 = 0;
    }
    return var_15;
}
