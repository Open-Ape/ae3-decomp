#include "common.h"

/* matching device: -fno-gcse recomputes the timer address when both paths join. */

/* matching device: -mvu0-use-vf1-vf31 enables the VU operations and the constant vector in vf0. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the architectural VU constant vector. */
register Vec unit asm("vf0");

struct Matrix { Vec r[4]; };

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, m.r[0]);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, p);
}

static inline Vec axisZ()
{
    Vec v;
    /* matching device: reserve a destination for the two partial writes to XYW and Z. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

/* Layout inferred from the timer copy, marker queries and model transforms. */
struct Model;
/* A 32-byte name string. As a union with chars its stores conflict with every load,
 * so the ID is read before the blank stores. */
union Name { s128 v[2]; char s[32]; };
struct Timer { Model *model; f32 markers[6]; s32 count; f32 speed, inverse; };
struct Actor { void *vt; s32 id; u8 pad[0xC]; Model *model; };
struct Param {
    u8 pad[0x60];
    Name animation;
    u8 pad80[0x20];
    Name bone, effect;
    s32 unkE0;
    f32 count;
};
struct Action {
    void *vt;
    Actor *actor;
    Param *param;
    Timer timer;
    f32 offset;
    s32 emitted;
};

extern "C" {
extern u8 D_00698E48[];
Timer func_003138C4(Model *, const Name *, f32);
s32 func_00313A88(Timer *);
f32 func_00313B20(Timer *);
f32 func_00313B34(Timer *, s32);
f32 func_0036F548(void *, f32, f32);
u8 func_00275ED4(Model *, s32);
Matrix func_00277E6C(Model *, const Name *);
void *BulletEntity_006AEAB8_create(Name *, const Name *, Vec, Vec, s32);

s32 func_0056E044(Action *p, s32 flags)
{
    Actor *actor = p->actor;
    Model *model = actor->model;
    s32 result = 1;
    if ((flags >> 1) & 1)
        return result;

    Timer *timer = &p->timer;
    if (!timer->model) {
        Timer t = func_003138C4(model, &p->param->animation, 1.0f);
        *timer = t;
        f32 duration = func_00313B34(timer, 1) - func_00313B34(timer, 0);
        p->offset = duration * func_0036F548(D_00698E48, 0.0f, 0.8f);
    } else if (func_00313A88(timer)) {
        return 2;
    }

    if (func_00313B20(&p->timer) < func_00313B34(&p->timer, 1)) {
        f32 duration = func_00313B34(&p->timer, 1) - func_00313B34(&p->timer, 0);
        f32 elapsed = func_00313B20(&p->timer) - func_00313B34(&p->timer, 0);
        if (p->emitted < p->param->count * (elapsed + p->offset) / duration) {
            if (func_00275ED4(model, 0)) {
                Matrix m = func_00277E6C(model, &p->param->bone);
                Vec forward = transform(m, axisZ());
                Vec origin = transform(m, unit);
                s32 id = actor->id;
                Name name;
                name.v[0] = 0;
                name.v[1] = 0;
                BulletEntity_006AEAB8_create(&name, &p->param->effect, origin, forward, id);
            }
            ++p->emitted;
        }
    }
    return 0;
}
}
