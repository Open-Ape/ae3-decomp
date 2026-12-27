#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSGenBombEntity.h"

void Entity_construct_base();
extern M2C_UNK MGSGenBombEntity_vtable;
extern M2C_UNK D_006FA1E0;

void MGSGenBombEntity_construct(MGSGenBombEntity *self, s32 arg1, s128 arg2, s128 arg3, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    Entity_construct_base(self, &D_006FA1E0, 0xA0, arg1, 4);
    self->place = arg2;
    self->direction = arg3;
    self->f80 = fparg0;
    self->minimumSpeed = fparg1;
    self->maximumSpeed = fparg2;
    self->interval = fparg3;
    self->vtable = &MGSGenBombEntity_vtable;
    *(s32 *)&self->timer = 0;
}
