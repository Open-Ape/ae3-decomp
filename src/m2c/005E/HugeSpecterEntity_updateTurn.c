#include "common.h"
#include "game/entity/HugeSpecterEntity.h"

f32 hugeSpecter_wrapAngle(f32);
s32 isInsideSpan(f32, f32, f32);

/* matching device: max.s */
static inline f32 EE_fmaxx(f32 a, f32 b) { f32 r; __asm__("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b)); return r; }
/* Turns the giant Specter towards the wanted direction with a soft start and lets the turn fade out; called in every
 * update. */
void HugeSpecterEntity_updateTurn(HugeSpecterEntity *self) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 temp_f20;
    f32 temp_f2;

    if (self->turned == 0) {
        temp_f2 = self->turnSpeed;
        if (temp_f2 > 0.0f) {
            temp_f1 = self->yawSpeed + (temp_f2 * 0.099999994f);
            self->yawSpeed = temp_f1;
            if (temp_f2 < temp_f1) {
                self->yawSpeed = temp_f2;
            }
        } else {
            self->yawSpeed = EE_fmaxx(temp_f2, (f32) (self->yawSpeed + (temp_f2 * 0.099999994f)));
        }
        temp_f20 = self->yaw;
        temp_f0 = temp_f20 + self->yawSpeed;
        self->yaw = temp_f0;
        self->yaw = hugeSpecter_wrapAngle(temp_f0);
        if (isInsideSpan(self->goalYaw, temp_f20, self->yawSpeed) != 0) {
            self->turned = 1U;
            self->turnSpeed = 0.0f;
            self->yaw = (f32) self->goalYaw;
        }
    } else {
        temp_f0_2 = self->yaw + self->yawSpeed;
        self->yaw = temp_f0_2;
        self->yaw = hugeSpecter_wrapAngle(temp_f0_2);
        temp_f1_2 = self->yawSpeed;
        self->yawSpeed = (f32) (temp_f1_2 - (temp_f1_2 * 0.099999994f));
    }
}
