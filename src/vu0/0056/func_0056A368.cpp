#include "common.h"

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

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline Vec horizontal(Vec v)
{
    typedef int Words __attribute__((vector_size(16)));
    typedef long long Pair __attribute__((vector_size(16)));
    Words xy;
    /* matching device: replace the Y lane with zero and keep ZW. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(0.0f), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(zw, (Pair)xy);
}

/* The timer, pair of joint matrices and direction are inferred from the call sites. */
struct Model { u8 pad[0x40]; Vec pos; s128 dir; };
struct Actor { void *vt; s32 id; u8 pad8[0xC]; Model *model; u8 pad18[8]; void **target; };
/* A 32-byte name string. Its stores conflict with every load (union with chars), so the
 * parameter pointer is read again after the two blank stores. */
union Name { s128 v[2]; char s[32]; };
struct Pose { Matrix first, second; s128 dir; };
struct Timer { Model *model; f32 markers[6]; s32 count; f32 speed, inverse; };
struct Param {
    u8 pad[0x60];
    Name animation;
    u8 pad80[0x20];
    Name bone, effect;
    u8 padE0[0xC];
    f32 angle;
};
struct Action { void *vt; Actor *actor; Param *param; Timer timer; };

extern "C" {
extern const Name D_00707060, D_00707080;
Timer func_003138C4(Model *, const Name *, f32);
s32 func_00313A88(Timer *);
s128 func_003167D4(void **);
s128 func_00312610(s128, Vec, f32);
void func_00276538(Model *, s128);
Pose func_00314640(Model *, s128, s128, f32);
void func_0030FDCC(Actor *, const Name *, const Matrix *);
u8 func_00275ED4(Model *, s32);
s32 func_00313C08(Timer *);
s128 func_00317CEC(s128, f32);
Matrix func_00277E6C(Model *, const Name *);
void *BulletEntity_006AEAB8_create(Name *, const Name *, Vec, s128, s32);

s32 func_0056A368(Action *p, s32 flags)
{
    Actor *actor = p->actor;
    Model *model = actor->model;
    void **target = actor->target;
    if ((flags >> 1) & 1)
        return 1;

    Timer *timer = &p->timer;
    if (!timer->model) {
        Timer t = func_003138C4(model, &p->param->animation, 1.0f);
        *timer = t;
    } else if (func_00313A88(timer)) {
        return 2;
    }

    Vec point = (Vec)func_003167D4(target);
    Vec delta = __builtin_mips5900_vsub(15, point, model->pos, point);
    Vec dir = normalize(horizontal(delta));
    func_00276538(model, func_00312610(model->dir, dir, 0.2f));

    s128 facing = model->dir;
    Pose pose = func_00314640(model, func_003167D4(target), facing, 1.0f);
    Name name = D_00707060;
    func_0030FDCC(actor, &name, &pose.first);
    name = D_00707080;
    func_0030FDCC(actor, &name, &pose.second);

    if (func_00275ED4(model, 0) && func_00313C08(timer)) {
        s32 id = actor->id;
        s128 direction = func_00317CEC(pose.dir, p->param->angle * 0.0174532905f);
        Matrix m = func_00277E6C(model, &p->param->bone);
        name.v[0] = 0;
        name.v[1] = 0;
        BulletEntity_006AEAB8_create(&name, &p->param->effect, transform(m, unit), direction, id);
    }
    return 0;
}
}
