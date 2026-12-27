#include "common.h"
#include "m2c_macros.h"

M2C_UNK Ribbon_drawLines(s32);

/* Draws the skid mark as thin lines, probably for tests; nothing calls it. */
void SkidMark_drawLines(s32 *arg0) {
    Ribbon_drawLines(*arg0);
}
