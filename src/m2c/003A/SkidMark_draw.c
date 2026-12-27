#include "common.h"
#include "m2c_macros.h"

M2C_UNK Ribbon_drawOnGround(s32, s128, f32);

/* Draws the skid mark flat on the ground with the given color and half width; the car calls it for two wheels every
 * frame. */
void SkidMark_draw(s32 *arg0, s128 arg1, f32 argf0) {
    Ribbon_drawOnGround(*arg0, arg1, argf0);
}
