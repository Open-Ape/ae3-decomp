#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **entities_findByName(s32);
M2C_UNK Animator_setMotionByName(s32, s32);
M2C_UNK Animator_setFirstTime(s32, f32);
f32 Animator_getLength(s32, M2C_UNK);
M2C_UNK Model_setTime(void *, f32);
extern s128 D_007176B0; /* Sets the motion of the model each frame to the place that fits the turning handle; it never ends. */
/* "Trigger" */

s32 OrderAnimRollerPlay_run(s32 arg0, void *arg1) {
    f32 temp_f20;
    f32 temp_f21;
    s32 temp_s0;
    Entity *entity;
    void *temp_s1;

    entity = entities_findByName(arg0 + 0x70);
    temp_f21 = ((TriggerPart *)entity->vtable->query(entity, D_007176B0))->value;
    temp_s1 = M2C_FIELD(arg1, void **, 0x20);
    temp_s0 = M2C_FIELD(temp_s1, s32 *, 0xFC);
    if (temp_s0 != 0) {
        Animator_setMotionByName(temp_s0, arg0 + 0x50);
        temp_f20 = Animator_getLength(temp_s0, 0) * temp_f21;
        Animator_setFirstTime(temp_s0, temp_f20);
        Model_setTime(temp_s1, temp_f20);
    }
    return 0;
}
