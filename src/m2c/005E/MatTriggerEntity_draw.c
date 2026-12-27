#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MatTriggerEntity.h"

f64 fptodp(f32);
f32 Animator_getTime();
f32 Animator_getLength();
void drawDebugTextAt(s128, const void *, ...);
extern M2C_UNK D_007196E8;
extern M2C_UNK D_00719738;

void MatTriggerEntity_draw(MatTriggerEntity *self) {
    s128 temp_s0;
    f64 temp_s1;
    s32 temp_s3;
    u8 temp_s2;

    temp_s3 = M2C_FIELD(self->model, s32 *, 0xFC);
    if (temp_s3 != 0) {
        temp_s0 = self->position;
        temp_s2 = M2C_FIELD(self, u8 *, 0x5C);
        temp_s1 = fptodp(Animator_getTime(temp_s3, 0));
        drawDebugTextAt(temp_s0, &D_007196E8, &self->ownName, temp_s2, &self->animationOff, &self->animationOn, temp_s1, fptodp(Animator_getLength(temp_s3, 0)));
        return;
    }
    drawDebugTextAt(self->transform.position, &D_00719738);
}
