#include "common.h"

#include "m2c_ee_packed.h"
#include "mmi.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU operations and the constant vector in vf0. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the architectural VU constant vector. */
register Vec unit asm("vf0");

struct Matrix { Vec r[4]; };

/* matching device: pack the low words of the scalar arguments before joining both pairs. */
static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, m.r[0], p, 1, m.r[0]);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.r[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.r[3], p, 8, p);
}

/* Layout inferred from the animation names, timer and effect arguments. */
struct Model;
struct Name { s128 v[2]; };
struct State { s32 first, second; };
struct Actor { u8 pad[0x14]; Model *model; };
struct Param { u8 pad[0x20]; Name next, animation, alternate; };
struct Timer { Model *model; f32 markers[6]; s32 count; f32 speed, inverse; };
struct Action {
    void *vt;
    Actor *actor;
    State state;
    Param *param;
    Timer timer;
    u8 pad3C;
    /* matching device: a byte, not a bool, keeps its store ahead of the next pointer load. */
    u8 active;
    void *object;
};

static inline bool last(const Param *param)
{
    return EQ128_ZERO(param->alternate.v[0]) && EQ128_ZERO(param->alternate.v[1]);
}

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }

/* matching device: func_00165518 and func_0036252C take the vector as a float vector here; their own files take 128-bit integers. */
extern "C" {
extern const State D_00707208;
extern const Name D_00707220, D_00707240, D_00707260, D_00707280;
void func_003138C4(Timer *, Model *, const Name *, f32);
Matrix func_00277E6C(Model *, const Name *);
void *func_00165518(s128 *, Name *, Vec, s128);
s32 func_0036252C(const Name *, Vec, s32, s32, u8, s32, u8, f32);
s32 func_00221668(void *);
void func_0020C0F8(f32, f32, f32, f32);
s32 func_00313A88(Timer *);
f32 func_00313B34(Timer *, s32);
void func_00313A74(Timer *, f32);
s32 func_00316174(Action *, s32);

s32 func_0056B688(Action *p, s32 flags)
{
    Timer *timer = &p->timer;
    Model *model = p->actor->model;
    Timer t;
    Matrix matrix;
    Name name;
    struct { s128 handle; Name effect; } work;
    State copy, next;
    if (!timer->model) {
        func_003138C4(&t, model, &p->param->animation, 1.0f);
        *timer = t;
        name = D_00707220;
        new (&matrix) Matrix(func_00277E6C(model, &name));
        name = D_00707240;
        work.effect = name;
        Vec point = transform(matrix, unit);
        func_00165518(&work.handle, &work.effect, point, pack(2.0f, 2.0f, 2.0f, 1.0f));
        name = D_00707260;
        func_0036252C(&name, point, 64, 64, 0, 0, 0, 1.0f);
        name = D_00707280;
        func_0036252C(&name, point, 64, 64, 0, 0, 0, 1.0f);
        if (func_00221668(p->object))
            func_0020C0F8(0.2f, 2.0f, 0.3f, 0.0f);
    } else if (func_00313A88(timer)) {
        p->active = 0;
        Param *param = p->param;
        if (last(param)) {
            func_003138C4(&t, model, &param->next, 1.0f);
            *timer = t;
            func_00313A74(timer, func_00313B34(timer, 0));
            copy = D_00707208;
            p->state = copy;
            next = copy;
            return func_00316174(p, flags);
        }
        return 2;
    }
    return 0;
}
}
