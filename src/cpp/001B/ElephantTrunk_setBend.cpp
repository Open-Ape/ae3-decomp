#include "common.h"

/* Each sign selects two 32-byte names. The final model load follows both calls. */
typedef int Words __attribute__((vector_size(16)));
struct Name { Words lo, hi; };
struct MotionModel {
    u8 pad[0x158];
    f32 speed;
    u8 pad15C[0x169 - 0x15C];
    bool active;
};
struct Motion {
    MotionModel *model;
    f32 value;
};

extern "C" {
extern Name D_006D5A80, D_006D5AA0, D_006D5AC0, D_006D5AE0;
s32 Puppet_setMotion(MotionModel *, Name *, s32, s32, f32);
f32 Puppet_getMotionLength(MotionModel *, s32, s32);

/* During suction, blends the centered trunk pose toward the right for negative values or the left for positive values. */
void ElephantTrunk_setBend(Motion *self, f32 value)
{
    Name name;
    MotionModel *target;
    if (value < 0.0f) {
        target = self->model;
        name = D_006D5A80;
        Puppet_setMotion(target, &name, 1, 1, 0.0f);
        Puppet_getMotionLength(target, 0, 1);
        target = self->model;
        name = D_006D5AA0;
        Puppet_setMotion(target, &name, 1, 1, 0.0f);
        Puppet_getMotionLength(target, 0, 1);

        MotionModel *model = self->model;
        self->value = value;
        model->active = true;
        model->speed = -value;
    } else {
        target = self->model;
        name = D_006D5AC0;
        Puppet_setMotion(target, &name, 1, 1, 0.0f);
        Puppet_getMotionLength(target, 0, 1);
        target = self->model;
        name = D_006D5AE0;
        Puppet_setMotion(target, &name, 1, 1, 0.0f);
        Puppet_getMotionLength(target, 0, 1);

        MotionModel *model = self->model;
        self->value = value;
        model->active = true;
        model->speed = value;
    }
}
}
