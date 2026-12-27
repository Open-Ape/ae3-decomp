/* matching device: -mvu0-use-vf1-vf31 keeps the matrix product in the VU. */
#include "game/entity/DropableEntity.h"

typedef float Vec __attribute__((vector_size(16)));
struct Matrix { Vec x, y, z, w; };
/* The two transforms feed the model and the object's world position. */
struct Model { u8 pad[0x30]; u8 active; };

extern "C" {
void EntitySwitches_takeMessages(void *);
void EntityStateMachine_preDraw(void *);
Matrix *EntityTransform_makeMatrix(void *);
void Matrix_construct(Matrix *);
void Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void Model_setMatrix(Model *, const Matrix *);
u8 EntitySwitches_isSensorOn(void *);
u8 EntitySwitches_isCollisionOn(void *);
u8 EntitySwitches_isDisplayOn(void *);
void *Model_getShapes(Model *);
void *Model_getCollision(Model *);
s32 SensorSet_submit(void *, DropableEntity *, s32, s32);
s32 isDebugDisplayOn();
void SensorSet_draw(void *, s32);
s32 ModelCollision_submit(void *, DropableEntity *);

/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");
/* matching device: accumulate the product in row order before writing the position. */
static inline Vec origin(const Matrix &m)
{
    Vec acc = __builtin_mips5900_vmulbc(15, m.x, unit, 1, m.x);
    /* matching device: load the Y row after the state byte has been copied. */
    const volatile Vec &row = m.y;
    Vec y = row;
    acc = __builtin_mips5900_vmaddbc(15, acc, y, unit, 2, y);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.z, unit, 4, m.z);
    return __builtin_mips5900_vmaddbc(15, acc, m.w, unit, 8, m.w);
}

void DropableEntity_preDraw(DropableEntity *self)
{
    Matrix world, local;
    Matrix *base = (Matrix *)self->base;
    EntitySwitches_takeMessages(&self->visibility);
    EntityStateMachine_preDraw(self->states);
    self->touched = false;
    self->hit = false;
    Matrix *first = EntityTransform_makeMatrix(&self->carried);
    Matrix_construct(&local);
    Matrix_multiply(&local, base, first);
    Matrix *second = EntityTransform_makeMatrix(&self->local);
    Matrix_construct(&world);
    Matrix_multiply(&world, &local, second);
    Model_setMatrix((Model *)self->model, &world);
    /* matching device: order the state byte with the second matrix row. */
    (volatile bool &)self->trigger.on = self->trigger.next;
    self->position = origin(world);
    if (EntitySwitches_isSensorOn(&self->visibility)) {
        SensorSet_submit(Model_getShapes((Model *)self->model), self, -1, 0);
        if (isDebugDisplayOn())
            SensorSet_draw(Model_getShapes((Model *)self->model), -1);
    }
    if (EntitySwitches_isCollisionOn(&self->visibility))
        ModelCollision_submit(Model_getCollision((Model *)self->model), self);
    Model *model = (Model *)self->model;
    model->active = EntitySwitches_isDisplayOn(&self->visibility);
}
}
