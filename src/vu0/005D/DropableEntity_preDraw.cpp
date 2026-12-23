/* matching device: -mvu0-use-vf1-vf31 keeps the matrix product in the VU. */
#include "game/entity/DropableEntity.h"

typedef float Vec __attribute__((vector_size(16)));
struct Matrix { Vec x, y, z, w; };
/* The two transforms feed the model and the object's world position. */
struct Model { u8 pad[0x30]; u8 active; };

extern "C" {
void func_00381ACC(void *);
void EntityStateMachine_preDraw(void *);
Matrix *func_0037A1CC(void *);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00267F8C(Model *, const Matrix *);
u8 func_00381A78(void *);
u8 func_00381A94(void *);
u8 func_00381AB0(void *);
void *func_002689F8(Model *);
void *func_00268A50(Model *);
s32 func_00285C44(void *, DropableEntity *, s32, s32);
s32 isDebugDisplayOn();
void func_00285C7C(void *, s32);
s32 func_002460A0(void *, DropableEntity *);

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
    func_00381ACC(&self->visibility);
    EntityStateMachine_preDraw(self->states);
    self->touched = false;
    self->hit = false;
    Matrix *first = func_0037A1CC(&self->carried);
    func_00441F40(&local);
    func_00441F70(&local, base, first);
    Matrix *second = func_0037A1CC(&self->local);
    func_00441F40(&world);
    func_00441F70(&world, &local, second);
    func_00267F8C((Model *)self->model, &world);
    /* matching device: order the state byte with the second matrix row. */
    (volatile bool &)self->trigger.on = self->trigger.next;
    self->position = origin(world);
    if (func_00381A78(&self->visibility)) {
        func_00285C44(func_002689F8((Model *)self->model), self, -1, 0);
        if (isDebugDisplayOn())
            func_00285C7C(func_002689F8((Model *)self->model), -1);
    }
    if (func_00381A94(&self->visibility))
        func_002460A0(func_00268A50((Model *)self->model), self);
    Model *model = (Model *)self->model;
    model->active = func_00381AB0(&self->visibility);
}
}
