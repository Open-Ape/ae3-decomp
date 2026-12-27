#include "common.h"
#include "m2c_macros.h"

M2C_UNK Ribbon_drawNarrowing(s32, s128, f32);

/* Draws the skid mark as a strip that becomes narrower toward its old end; nothing calls it. */
void SkidMark_drawNarrowing(s32 *arg0, s128 arg1, f32 argf0) {
    Ribbon_drawNarrowing(*arg0, arg1, argf0);
}
