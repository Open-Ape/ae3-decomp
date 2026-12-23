/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: use the architectural VU constant vector. */
register Vec unit asm("vf0");

namespace {

/* Layouts and names are inferred from the matrix calls, the animation timer and the joint and effect names. */
struct Action;
typedef s32 (Action::*Handler)(s32);
struct State {
    Handler handler;
    /* Returning the handler gives the second local copy that retail makes. */
    Handler set(Handler next) { return handler = next; }
};
union Name {
    struct { s128 lo, hi; } part;
    char text[32];
};
struct NameData { s128 lo, hi; };
struct Matrix {
    s128 row[4];
    Matrix() {}
    Matrix(const Matrix &o)
    {
        row[0] = o.row[0];
        row[1] = o.row[1];
        row[2] = o.row[2];
        row[3] = o.row[3];
    }
};
struct Pose { Matrix arm, neck; s128 dir; };
struct Model { u8 pad[0x50]; s128 dir; };
struct Actor { void *vt; s32 id; u8 pad8[0xC]; Model *model; };
struct Param {
    u8 pad[0x60];
    NameData animation;
    u8 pad80[0x20];
    NameData bone, effect;
    u8 padE0[8];
    f32 end, padEC, period, swing, interval;
};
struct Action {
    void *vt;
    Actor *actor;
    State state;
    u8 pad10[8];
    Param *param;
    u8 pad1C[4];
    s128 target;
    u8 pad30[4];
    f32 timer;
    s32 repeats, shots;
};

}

extern "C" {
extern const Handler D_00708D50, D_00708E38, D_00708E40;
extern const NameData D_00708E50, D_00708E70;
extern f32 D_00635488;
s32 func_00276B68(Model *, const NameData *, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
u8 func_00207F84();
s32 func_00316174(Action *, s32);
s32 func_00318304(Actor *);
Matrix func_00277E6C(Model *, const NameData *);
void *BulletEntity_006AEAB8_create(NameData *, const NameData *, Vec, Vec, s32);
Pose func_00314640(Model *, s128, s128, f32);
void func_0030FDCC(Actor *, const NameData *, const Matrix *);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
}

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], p, 1, (Vec)m.row[0]);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)m.row[3], p, 8, p);
}

/* The stores go through a union with the text, so they stay behind the loads of the call's arguments. */
static inline void clear(NameData &name)
{
    ((Name *)&name)->part.lo = 0;
    ((Name *)&name)->part.hi = 0;
}

/* matching device: inline the rotation so its local and its result keep separate stack slots. */
static inline __attribute__((always_inline)) Matrix rotateZ(f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 xy = m2c_ee_ppacw_bits(s, c);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 x = m2c_ee_ppacw(zw, xy);
    s128 y = func_0044BD3C(-s, c, 0.0f, 0.0f);
    s128 z = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f);
    s128 w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

extern "C" s32 func_0057DEBC(Action *self, s32 arg)
{
    f32 zero = 0.0f;
    Actor *actor = self->actor;
    Model *model = actor->model;

    if (self->timer < zero) {
        if (func_00276B68(model, &self->param->animation, 0, 0, zero))
            func_002767F4(model);
        func_002773D4(model, 0, 0);
        self->timer = zero;
    }
    self->timer += D_00635488;
    if (self->param->end <= self->timer) {
        self->repeats--;
        self->shots = 0;
        self->timer = -1.0f;
        if (func_00207F84())
            self->state.set(self->repeats ? D_00708D50 : D_00708E38);
        else
            self->state.set(self->repeats ? D_00708E38 : D_00708E40);
        return func_00316174(self, arg);
    }

    if (self->shots < self->timer / self->param->interval) {
        if (func_00318304(actor)) {
            Matrix m = func_00277E6C(model, &self->param->bone);
            NameData name;
            Vec forward = __builtin_mips5900_vsub(11, unit, unit, forward);
            forward = __builtin_mips5900_vaddbc(4, unit, unit, 8, forward);
            Vec point = transform(m, unit);
            Vec direction = transform(m, forward);
            s32 id = actor->id;
            clear(name);
            BulletEntity_006AEAB8_create(&name, &self->param->effect, point, direction, id);
        }
        self->shots++;
    }

    f32 wave = fastSin(self->timer * 6.2831855f / self->param->period);
    Matrix rotation = rotateZ(self->param->swing * 0.0174532905f * wave);
    Pose pose = func_00314640(model, self->target, model->dir, 1.0f);
    Matrix arm;
    func_00441F40(&arm);
    func_00441F70(&arm, &pose.arm, &rotation);
    NameData name;
    name = D_00708E50;
    func_0030FDCC(actor, &name, &arm);
    name = D_00708E70;
    func_0030FDCC(actor, &name, &pose.neck);
    return 0;
}
