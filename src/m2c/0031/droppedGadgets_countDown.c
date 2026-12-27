#include "dropped_gadget.h"

extern s32 D_00696D00;

/* Counts the frames of the wait and ends it. */
void droppedGadgets_countDown(void) {
    s32 temp_t6;

    temp_t6 = D_00696D00 - 1;
    if (D_00696D00 != 0) {
        D_00696D00 = temp_t6;
        if (temp_t6 == 0) {
            D_00696CA0.waits = 0;
            D_00696CD0.waits = 0;
        }
    }
}
