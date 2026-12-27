#include "common.h"

extern f32 game_pictureTime;
s32 enemy_ActionMachine_dispatch(void *, s32);

/* Turns at two revolutions per second and, only on overshooting the target, clamps the angle, requests shooting and
 * signals turn completion. */
s32 ShieldRobotTurn_updateBusy(u8 *self, void *other)
{
    u8 *obj = *(u8 **)(self + 4);
    f32 target = *(f32 *)(obj + 0x6F4);
    f32 current = *(f32 *)(obj + 0x6E0);
    if (current != target) {
        if (current < target) {
            current += game_pictureTime * 12.566371f;
            if (current > target) {
                current = target;
                *(f32 *)(obj + 0x6F4) = target - 3.1415927f;
                enemy_ActionMachine_dispatch(obj + 0x638, 3);
                enemy_ActionMachine_dispatch(other, 2);
            }
        } else {
            current -= game_pictureTime * 12.566371f;
            if (current < target) {
                current = target;
                *(f32 *)(obj + 0x6F4) = target + 3.1415927f;
                enemy_ActionMachine_dispatch(obj + 0x638, 3);
                enemy_ActionMachine_dispatch(other, 2);
            }
        }
        u8 *out = *(u8 **)(self + 4);
        *(f32 *)(out + 0x6E0) = current;
        *(f32 *)(out + 0x6EC) = 3.1415927f;
    }
    return 0;
}
