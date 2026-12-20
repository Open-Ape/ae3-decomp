/* matching device: -mvu0-use-vf1-vf31 keeps the matrix product in the VU. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
struct Matrix { Vec x, y, z, w; };
/* The two transforms feed the model and the object's world position. */
struct Model { u8 pad[0x30]; u8 active; };
struct Self {
    u8 pad[0x30];
    Vec pos;
    u8 pad40[0x1C];
    /* matching device: order the state byte with the second matrix row. */
    volatile u8 last;
    u8 pad5D[15];
    u8 current;
    u8 pad6D[0x153];
    Matrix base;
    u8 first[0x150];
    u8 second[0x70];
    Model *model;
    bool a, b;
    u8 pad3C6[0x4A];
    void *handle;
    u8 pad414[8];
    u8 state[4];
};

extern "C" {
void func_00381ACC(void *);
void func_003785C8(void *);
Matrix *func_0037A1CC(void *);
void func_00441F40(Matrix *);
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00267F8C(Model *, const Matrix *);
u8 func_00381A78(void *);
u8 func_00381A94(void *);
u8 func_00381AB0(void *);
void *func_002689F8(Model *);
void *func_00268A50(Model *);
s32 func_00285C44(void *, Self *, s32, s32);
s32 func_0037A7AC();
void func_00285C7C(void *, s32);
s32 func_002460A0(void *, Self *);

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

void func_005D6BEC(Self *self)
{
    Matrix world, local;
    Matrix *base = &self->base;
    func_00381ACC(self->state);
    func_003785C8(self->handle);
    self->a = false;
    self->b = false;
    Matrix *first = func_0037A1CC(self->first);
    func_00441F40(&local);
    func_00441F70(&local, base, first);
    Matrix *second = func_0037A1CC(self->second);
    func_00441F40(&world);
    func_00441F70(&world, &local, second);
    func_00267F8C(self->model, &world);
    self->last = self->current;
    self->pos = origin(world);
    if (func_00381A78(self->state)) {
        func_00285C44(func_002689F8(self->model), self, -1, 0);
        if (func_0037A7AC())
            func_00285C7C(func_002689F8(self->model), -1);
    }
    if (func_00381A94(self->state))
        func_002460A0(func_00268A50(self->model), self);
    Model *model = self->model;
    model->active = func_00381AB0(self->state);
}
}
