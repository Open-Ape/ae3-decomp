#include "game/entity/CannonEntity.h"

struct Matrix {
    u128 m[4];
};

extern "C" {
void EntityStateMachine_preDraw(s32);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, u128);
void collision_addBox(s32, u128, Matrix *, u128, CannonEntity *, s32);
void CannonEntity_placeModels(CannonEntity *);
}

extern "C" void CannonEntity_preDraw(CannonEntity *self)
{
    s32 i;

    self->touched = 0;
    self->position = self->transform.position;
    EntityStateMachine_preDraw((s32)self->states);
    for (i = 0; i < 6; i++) {
        if (self->hasArea[i]) {
            Matrix copy;
            Matrix m;
            u128 rot = self->areas[i].rotation.quad;
            Matrix_construct(&m);
            copy = *Matrix_fromQuaternion(&m, rot);
            collision_addBox(1, self->areas[i].position, &copy, self->areas[i].scale, self, i + 100);
        }
    }
    CannonEntity_placeModels(self);
}
