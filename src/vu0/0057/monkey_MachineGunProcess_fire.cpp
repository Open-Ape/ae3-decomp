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
extern const Handler monkey_MachineGunProcess_Step_Turn, monkey_MachineGunProcess_Step_Reload, D_00708E40;
extern const NameData D_00708E50, D_00708E70;
extern f32 game_pictureTime;
s32 Puppet_setMotion(Model *, const NameData *, s32, s32, f32);
void Puppet_applyMotions(Model *);
f32 Puppet_getMotionLength(Model *, s32, s32);
u8 stage_isSnakeGame();
s32 monkeyProcess_update(Action *, s32);
s32 monkeyBody_canShoot(Actor *);
Matrix Puppet_markMatrixByName(Model *, const NameData *);
void *Bullet_create(NameData *, const NameData *, Vec, Vec, s32);
Pose MonkeyAimPose_construct(Model *, s128, s128, f32);
void monkeyBody_turnJoint(Actor *, const NameData *, const Matrix *);
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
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
    Matrix_construct(&m);
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    s128 xy = m2c_ee_ppacw_bits(s, c);
    s128 zw = m2c_ee_ppacw_bits(0.0f, 0.0f);
    s128 x = m2c_ee_ppacw(zw, xy);
    s128 y = simd_Vector_make(-s, c, 0.0f, 0.0f);
    s128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* Swings the monkey's arm during a burst, firing at regular intervals when allowed, then chooses the next step
 * according to the remaining bursts and game mode. */
extern "C" s32 monkey_MachineGunProcess_fire(Action *self, s32 arg)
{
    f32 zero = 0.0f;
    Actor *actor = self->actor;
    Model *model = actor->model;

    if (self->timer < zero) {
        if (Puppet_setMotion(model, &self->param->animation, 0, 0, zero))
            Puppet_applyMotions(model);
        Puppet_getMotionLength(model, 0, 0);
        self->timer = zero;
    }
    self->timer += game_pictureTime;
    if (self->param->end <= self->timer) {
        self->repeats--;
        self->shots = 0;
        self->timer = -1.0f;
        if (stage_isSnakeGame())
            self->state.set(self->repeats ? monkey_MachineGunProcess_Step_Turn : monkey_MachineGunProcess_Step_Reload);
        else
            self->state.set(self->repeats ? monkey_MachineGunProcess_Step_Reload : D_00708E40);
        return monkeyProcess_update(self, arg);
    }

    if (self->shots < self->timer / self->param->interval) {
        if (monkeyBody_canShoot(actor)) {
            Matrix m = Puppet_markMatrixByName(model, &self->param->bone);
            NameData name;
            Vec forward = __builtin_mips5900_vsub(11, unit, unit, forward);
            forward = __builtin_mips5900_vaddbc(4, unit, unit, 8, forward);
            Vec point = transform(m, unit);
            Vec direction = transform(m, forward);
            s32 id = actor->id;
            clear(name);
            Bullet_create(&name, &self->param->effect, point, direction, id);
        }
        self->shots++;
    }

    f32 wave = fastSin(self->timer * 6.2831855f / self->param->period);
    Matrix rotation = rotateZ(self->param->swing * 0.0174532905f * wave);
    Pose pose = MonkeyAimPose_construct(model, self->target, model->dir, 1.0f);
    Matrix arm;
    Matrix_construct(&arm);
    Matrix_multiply(&arm, &pose.arm, &rotation);
    NameData name;
    name = D_00708E50;
    monkeyBody_turnJoint(actor, &name, &arm);
    name = D_00708E70;
    monkeyBody_turnJoint(actor, &name, &pose.neck);
    return 0;
}
