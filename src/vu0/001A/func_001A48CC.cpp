#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for the model scale. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: form the two pairs in integer registers before the final vector pack. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

struct Matrix {
    u128 row[4];
    Matrix();
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_002764AC(void *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    func_00441F70(&result, &a, &b);
    return result;
}

static inline Matrix RotY(f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = Pack(c, 0.0f, -s, 0.0f);
    u128 y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = pos;
    return Matrix(m);
}

namespace {
/* Layout inferred from the joint setup and the virtual calls. */
struct Name { s128 a, b; };
struct Event;
struct State {
    struct Ops {
        u8 pad[0x20];
        s32 (*step)(State *, Event *, s32);
    } *ops;
};
struct Event { s32 value; State *state; };
struct Model {
    u8 pad[0x40];
    s128 position;
    u8 pad50[0x30];
    u128 scale;
};
struct Link;
struct Child {
    struct Ops {
        u8 pad[0x54];
        s32 (*update)(Child *, Link *);
    } *ops;
};
struct Link { Child *child; };
struct Entry { s32 value, other; };
struct Actor {
    u8 pad[4];
    void *parent;
    u8 pad8[8];
    Model *model;
    s32 index;
    u8 pad18[8];
    Matrix transform;
    s128 scale;
    u8 pad70[0x660];
    f32 leftAngle;
    u8 pad6D4[4];
    s32 left;
    f32 rightAngle;
    s32 right;
    u8 pad6E4[0xC];
    Matrix leftMatrix, inverse, rightMatrix;
    u8 joint[0x100];
    u8 entries[8];
    u8 pad8B8[4];
    s32 selected, slot;
    u8 pad8C4[0x1C];
    Link link;
    u8 pad8E4[0x18];
    Model *attachment;
    u8 pad900[0x3D0];
    u8 trail[1];
};
}

extern "C" {
s32 func_00277170(Model *, s32, s32);
void func_0017D2D8(void *);
void func_002764C8(Model *);
f32 func_00271EB8();
void func_00278014(Model *);
s32 func_00277C70(Model *, s32, Matrix *);
void func_00285774(s32, u128, void *, s32, f32);
Matrix *func_00275FF8(Model *);
Matrix *func_002764E4(Model *);
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix func_00277E6C(Model *, const Name &);
extern const Name D_00733C70;
void func_00275F78(Model *, const Matrix *);
void func_0018C1CC(void *, const s128 *, f32);
}

static inline Matrix Inverse(const Matrix &m)
{
    Matrix tmp;
    return *func_00359F44(&tmp, &m);
}

extern "C" s32 func_001A48CC(Actor *self, Event *event)
{
    State::Ops *ops = event->state->ops;
    /* matching device: keep the link spill after the state call. */
    asm("" : "+r"(ops));
    ops->step(event->state, event, event->value);
    Link *link = &self->link;
    /* matching device: add the actor base before applying the entry displacement. */
    u32 offset = (u32)self->selected * sizeof(Entry);
    Entry *entry = (Entry *)((u32)self + offset + 0x8B0);
    func_00277170(self->model, self->slot, entry->value);
    Matrix *base = func_002764AC(self->model);
    /* matching device: form the joint offsets before adding the matrix base. */
    Matrix *left = (Matrix *)(((u32)self->left << 6) + (u32)base);
    *left = self->leftMatrix * RotY(self->leftAngle);
    Matrix *right = (Matrix *)(((u32)self->right << 6) + (u32)base);
    *right = self->rightMatrix * RotY(self->rightAngle);
    func_0017D2D8(self->joint);
    func_002764C8(self->model);
    Model *model = self->model;
    Vec scale = (Vec)self->scale;
    Vec result = __builtin_mips5900_vmulf(15, scale, func_00271EB8(), scale);
    /* matching device: keep the input vector and the model live through the scale. */
    asm("" : "+j"(result) : "j"(scale), "m"(*model));
    model->scale = (u128)result;
    func_00278014(self->model);
    func_00277C70(self->model, self->index, &self->transform);
    func_00285774(1, self->transform.row[3], self->parent, 0, 10.0f);
    Matrix *world = func_00275FF8(self->model);
    Matrix *bones = func_002764E4(self->model);
    self->inverse = Inverse(*world * bones[self->left]);
    Matrix m = func_00277E6C(self->model, D_00733C70);
    if (self->attachment)
        func_00275F78(self->attachment, &m);
    link->child->ops->update(link->child, link);
    s128 pos = self->model->position;
    func_0018C1CC(self->trail, &pos, 1.0f);
    return 0;
}
