#include "game/entity/CannonEntity.h"

struct Matrix {
    u128 m[4];
};

extern "C" {
void EntityStateMachine_preDraw(s32);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, u128);
void func_0028572C(s32, u128, Matrix *, u128, CannonEntity *, s32);
void func_005CA998(CannonEntity *);
}

extern "C" void CannonEntity_preDraw(CannonEntity *self)
{
    s32 i;

    self->touched = 0;
    (u128 &)self->position = (u128 &)self->transform.position;
    EntityStateMachine_preDraw((s32)self->states);
    for (i = 0; i < 6; i++) {
        if (self->hasArea[i]) {
            Matrix copy;
            Matrix m;
            u128 rot = (u128 &)self->areas[i].rotation;
            func_00441F40(&m);
            copy = *func_00359E74(&m, rot);
            func_0028572C(1, (u128 &)self->areas[i].position, &copy, (u128 &)self->areas[i].scale, self, i + 100);
        }
    }
    func_005CA998(self);
}
