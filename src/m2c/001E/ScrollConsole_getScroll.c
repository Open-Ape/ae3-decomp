#include "common.h"
#include "m2c_macros.h"

/* Reads how far the lines are shifted against the frame of the console, in pixels, across and down. */
void ScrollConsole_getScroll(void *arg0, s32 *arg1, s32 *arg2) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg0, void **, 0x50);
    *arg1 = M2C_FIELD(temp_t6, s32 *, 0);
    *arg2 = M2C_FIELD(temp_t6, s32 *, 4);
}
