/* matching device: -mvu0-use-vf1-vf31 keeps vector calculations in VU0. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Quad __attribute__((vector_size(16)));
struct Name { s128 a, b; };
struct Result { s16 index, id; };
struct Param { u8 pad[0x254]; s32 id; };
struct Model {
    u8 pad[0x40];
    s128 position;
    u8 pad50[0x52];
    bool flag;
    u8 padA3;
    s32 state;
};
struct Owner { u8 pad[0x10]; u8 member[4]; };

extern "C" {
void func_0020A7C8(Vec *, s32, s32, s32);
void func_0027651C(Model *, s32);
void *func_00271764();
void func_00371424(void *, void *, s32);
struct Matrix { s128 x, y, z; Vec pos; };
Matrix *func_00275FF8(Model *);
s128 func_00359D08();
Result *func_0016563C(Result *, Name *, Matrix *);
s32 func_00195F18(Name *, s128, f32);
s32 func_0018C220(void *);
extern const Name D_00733060, D_006D23E0, D_006D2400;
}

/* Offsets inferred from the actor model and effect calls. */
struct Actor {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x8];
    Param *param;
    Model *model;
    u8 pad28[0x474];
    s32 state;
    u8 pad4A0[0x784];
    u8 effect[4];
};

extern "C" void func_00198F5C(s32, s32, Actor *self)
{
    Model *model = self->model;
    Matrix *src = func_00275FF8(model);
    Matrix m;
    __builtin_memcpy(&m, src, 48);

    m.pos = src->pos;
    Vec start = m.pos;
    Vec dir = (Vec)func_00359D08();
    Vec delta = __builtin_mips5900_vmulf(15, dir, 20.0f, dir);
    m.pos = __builtin_mips5900_vadd(15, start, delta, start);
    Result result;
    Name first;
    first = D_00733060;
    func_0016563C(&result, &first, &m);
    s128 origin = model->position;
    Name name = D_006D23E0;
    func_00195F18(&name, origin, 1.0f);
    if (!self->state) {
        name = D_006D2400;
        Name copy = name;
        func_0016563C(&result, &copy, func_00275FF8(model));
        func_0020A7C8(&func_00275FF8(self->model)->pos, 0, self->param->id, 0);
        func_0018C220(self->effect);
        func_0027651C(model, 0);
        model->state = 0;
        model->flag = false;
        func_00371424(func_00271764(), self->owner->member, 1);
    }
}
