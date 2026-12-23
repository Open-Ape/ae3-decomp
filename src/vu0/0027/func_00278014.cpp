/* matching device: -mvu0-use-vf1-vf31 for the two matrix products. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
struct Matrix { Vec x, y, z, w; };
/* Layout inferred from the matrix update and model visibility tests. */
struct Model {
    u8 pad[0x20]; u64 mask;
    u8 pad28[8]; u8 active;
    u8 pad31[7]; f32 weight;
    u8 pad3C[0x14]; Matrix world;
    u8 pad90[0x30]; s128 bounds;
};
struct View { u8 pad[0x58]; u64 mask; };
struct Control { u8 pad[0x14]; u8 dirty; };
struct Node {
    u8 pad[8]; u8 enabled;
    u8 pad09[3]; void *owner;
    u8 pad10[4]; Control *control;
    View *view;
    Model *model;
    u8 pad20[0x10];
    Vec pos, base, a, pad60, b, c;
    u8 update;
    u8 pad91[11]; f32 weight;
    u8 active, transform, registerOwner;
    u8 padA3;
    s32 arg1, arg2;
    u8 emit, useJoint;
    u8 padAE[2];
    f32 size, alpha;
    s32 joint;
    u8 padBC[0x14];
    void *group;
    s32 visible;
    u8 padD8[0x9D];
    s8 result;
    u8 flag;
};

/* matching device: vf0 holds the homogeneous origin. */
register Vec unit asm("vf0");

static inline Vec point(const Matrix &m, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, m.x, v, 1, m.x);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.y, v, 2, m.y);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.z, v, 4, m.z);
    return __builtin_mips5900_vmaddbc(15, acc, m.w, unit, 8, m.w);
}

static inline Words transform(const Model *m)
{
    Words v = (Words)m->bounds;
    Vec acc = __builtin_mips5900_vmulbc(15, m->world.x, (Vec)v, 1, m->world.x);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->world.y, (Vec)v, 2, m->world.y);
    acc = __builtin_mips5900_vmaddbc(15, acc, m->world.z, (Vec)v, 4, m->world.z);
    Words center = (Words)__builtin_mips5900_vmaddbc(15, acc, m->world.w, unit, 8, m->world.w);
    Words rotated = __builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(s128)0));
    s32 radius;
    /* matching device: extract the radius and pack it into W. */
    __asm__("sll %0,%1,0" : "=r"(radius) : "r"(rotated));
    Words zw;
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(radius), "r"(center));
    return (Words)__builtin_mips5900_pcpyld((Pair)__builtin_mips5900_prot3w(zw), (Pair)center);
}

extern u8 D_006354F7;
extern "C" {
Matrix func_002746E0(Vec *, Vec *, Vec *, Vec *, Vec *);
s32 func_00267F8C(Model *, const Matrix *);
s32 func_002799C4(void *, Vec);
s32 func_00281710(View *, Words, f32 *);
void func_0027728C(Node *, s32);
void *func_002689F8(Model *);
s32 func_00285C44(void *, void *, s32, s32);
void *func_00268A50(Model *);
s32 func_002460A0(void *, void *);
s32 func_00275ED4(Node *, s32);
void func_00441F40(Matrix *);
void *func_00268AA4(Model *);
s32 func_00256490(void *, s32, Matrix *);
void func_00285EEC(Vec, void *, f32, f32);

void func_00278014(Node *p)
{
    f32 distance;
    if (!p->enabled) {
        p->model->active = 0;
        return;
    }
    if (D_006354F7)
        p->flag = 0;
    if (p->transform) {
        Matrix world = func_002746E0(&p->base, &p->a, &p->b, &p->c, &p->pos);
        func_00267F8C(p->model, &world);
    }
    p->model->weight = p->weight;
    p->visible = func_002799C4(p->group, p->model->world.w);
    p->result = func_00281710(p->view, transform(p->model), &distance);
    if (p->update) {
        if (distance < 150.0f) func_0027728C(p, 0);
        else if (distance < 250.0f) func_0027728C(p, 1);
        else if (distance < 350.0f) func_0027728C(p, 2);
        else func_0027728C(p, 3);
    }
    if (p->owner) {
        func_00285C44(func_002689F8(p->model), p->owner, p->arg1, p->arg2);
        if (p->registerOwner)
            func_002460A0(func_00268A50(p->model), p->owner);
    }
    if (p->flag && !p->visible)
        p->model->active = 0;
    else
        p->model->active = p->active;
    s32 ready = p->flag ? func_00275ED4(p, 1) : 1;
    if (ready && p->emit && p->model->active && (p->model->mask & p->view->mask)) {
        if (p->useJoint) {
            if (p->joint >= 0) {
                Matrix joint;
                func_00441F40(&joint);
                func_00256490(func_00268AA4(p->model), p->joint, &joint);
                f32 size = p->size, alpha = p->alpha;
                func_00285EEC(point(joint, unit), p->owner, size, alpha);
            }
        } else {
            Vec &pos = p->transform ? p->base : p->model->world.w;
            f32 size = p->size, alpha = p->alpha;
            func_00285EEC(pos, p->owner, size, alpha);
        }
    }
    p->control->dirty = 0;
}
}
