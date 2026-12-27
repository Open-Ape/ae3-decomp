#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/enemy_MonkeyRider.h"

M2C_UNK Puppet_preDraw(s32);

/* Prepares the mounted monkey's puppet for drawing if it exists. */
s32 enemy_MonkeyRider_preDraw(enemy_MonkeyRider *self) {
    s32 temp_t7;

    temp_t7 = (s32)self->anim;
    if (temp_t7 != 0) {
        Puppet_preDraw(temp_t7);
    }
    return 0;
}
