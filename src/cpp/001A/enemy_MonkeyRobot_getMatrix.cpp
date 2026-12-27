#include "common.h"
#include "name_compare.h"
#include "placeholder.h"

extern s128 D_006D3C50;
extern s128 D_006D3C60;

/* Gives out the matrix called target0 or robo_target0, at which others aim, while the big robot is active and has
 * health. */
extern "C" s32 enemy_MonkeyRobot_getMatrix(u8 *arg0, s32 arg1, s32 arg2, s128 arg3, u8 *arg4) {
    if ((FIELD(arg0, u8, 0x7C1) != 0) && !(FIELD(arg0, f32, 0x7BC) <= 0.0f) && (sameName(arg3, D_006D3C50) || sameName(arg3, D_006D3C60))) {
        FIELD(arg4, s128, 0) = (s128) FIELD(arg0, s128, 0x70);
        FIELD(arg4, s128, 0x10) = (s128) FIELD(arg0, s128, 0x80);
        FIELD(arg4, s128, 0x20) = (s128) FIELD(arg0, s128, 0x90);
        FIELD(arg4, s128, 0x30) = (s128) FIELD(arg0, s128, 0xA0);
        return 1;
    }
    return 0;
}
