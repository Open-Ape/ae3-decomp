#include "common.h"

/* Shifts one stored address or offset by a distance and leaves 0 alone; used when a motion file is converted. */
void i3d_addToAddress(s32 *arg0, s32 arg1) {
    s32 temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != 0) {
        *arg0 = temp_t7 + arg1;
    }
}
