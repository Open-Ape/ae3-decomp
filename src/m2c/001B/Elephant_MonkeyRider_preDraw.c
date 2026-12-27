#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/Elephant_MonkeyRider.h"

M2C_UNK Puppet_preDraw(s32);

/* Prepares the model of the riding monkey for drawing, if a monkey sits there. */
s32 Elephant_MonkeyRider_preDraw(Elephant_MonkeyRider *self) {
    s32 temp_t7;

    temp_t7 = (s32)self->unknown_8;
    if (temp_t7 != 0) {
        Puppet_preDraw(temp_t7);
    }
    return 0;
}
