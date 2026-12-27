/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

/* matching device: vector halves keep the two name copies in order. */
struct Name { Vec lo, hi; };
struct Result { s16 index, id; };
/* Copied one row at a time and read into a vector register. */
struct Row {
    u128 q;
    Row() {}
    Row(const Row &b) { q = b.q; }
    Row &operator=(const Row &b) { q = b.q; return *this; }
    Vec get() const { u128 t = q; return (Vec)t; }
};
struct Matrix {
    Row x, y, z, pos;
    Matrix();
};

/* matching device: a plain copy of the matrix, with no constructor call. */
struct Frame { u128 x, y, z, pos; };

/* Layouts inferred from the aim test, the two timers and the muzzle lookups. */
struct Model { u8 pad[0x40]; Vec position; };
struct Owner {
    u8 pad0[0x14];
    s32 id;
    u8 pad18[8];
    Model *model;
    u8 pad24[0x69C - 0x24];
    void *target;
    u8 pad6A0[0x40];
    f32 angle;
    u8 pad6E4[8];
    f32 limit;
    u8 pad6F0[0x50];
    Matrix inverse;
};
struct Turret {
    void *unused;
    Owner *owner;
    f32 duration, interval;
    s32 side;
};

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
extern "C" {
extern f32 game_pictureTime;
extern const Name D_006D3520, D_006D3540, D_006D3560, D_006D3580, D_006D35A0;
extern const char D_006D35C0[];
extern Name D_00733C90, D_00733CB0;
void effects_playWithMatrix(Result *, const Name *, const Matrix *);
s32 enemy_ActionMachine_dispatch(void *, s32);
s32 shieldRobot_playSound(const Name *, Vec, f32);
/* matching device: the points and directions of these calls stay in vector registers here. */
Vec entity_getNearestTargetPoint(void *, Vec);
void *Bullet_create(const Name *, const char *, u128, Vec, s32);
s32 Puppet_isOnScreen(Model *, s32);
/* matching device: both arms build the returned matrix in one shared frame. */
Frame Puppet_markMatrixByName(Model *, const Name *);
}

static inline Vec transform(const Matrix &m, Vec p)
{
    Vec t = p;
    t = __builtin_mips5900_vmulbc(15, m.x.get(), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.y.get(), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.z.get(), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.pos.get(), unit, 8, t);
}

static inline Vec rotate(const Matrix &m, Vec v)
{
    Vec t = v;
    t = __builtin_mips5900_vmulbc(15, m.x.get(), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.y.get(), v, 2, t);
    return __builtin_mips5900_vmaddbc(15, t, m.z.get(), v, 4, t);
}

static inline u128 scale(Vec v, f32 k)
{
    Vec result = __builtin_mips5900_vmulf(15, v, k, v);
    return (u128)result;
}

/* Replaces the Y lane while keeping X, Z and W. */
static inline u128 withY(Vec v, f32 y)
{
    Pair xy;
    /* matching device: insert Y in the low pair in a general register. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Pair zw = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: extract the low word. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 result;
    /* matching device: extract the low word of the sum. */
    asm("sll %0,%1,0" : "=r"(result) : "r"(d));
    return result;
}

static inline Vec forward()
{
    Vec v;
    /* matching device: the two masked writes define all four lanes before use. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(11, unit, unit, v);
    return __builtin_mips5900_vaddbc(4, unit, unit, 8, v);
}

static inline Vec negated(Vec a)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, a, zero);
}

static inline void assign(Matrix &m, const Frame &f)
{
    m.x.q = f.x;
    m.y.q = f.y;
    m.z.q = f.z;
    m.pos.q = f.pos;
}

/* Turns the gun toward the target and fires the two muzzles in turn. */
extern "C" s32 ShieldRobotShoot_updateBusy(Turret *self, void *task)
{
    Owner *owner = self->owner;
    u128 flat = withY(transform(owner->inverse, entity_getNearestTargetPoint(owner->target, owner->model->position)), 0.0f);
    f32 distance = __builtin_sqrtf(dot((Vec)flat, (Vec)flat));
    if (distance > 1e-10f)
        flat = scale((Vec)flat, 1.0f / distance);
    f32 side = dot((Vec)flat, negated(forward()));
    if (__builtin_fabsf(side) > 0.1f) {
        Owner *owner = self->owner;
        f32 step = game_pictureTime;
        f32 angle = owner->angle;
        owner->angle = getX(flat) >= 0.0f ? angle - step : angle + step;
        owner->limit = 3.1415927f;
    }

    self->interval -= game_pictureTime;
    if (self->interval <= 0.0f) {
        Matrix muzzle;
        if (Puppet_isOnScreen(self->owner->model, 0)) {
            Frame frame;
            Name name;
            Result result;
            /* matching device: one name copy per muzzle, each with its own stack slot. */
            Name right, left;
            if (self->side) {
                new (&frame) Frame(Puppet_markMatrixByName(self->owner->model, &D_00733C90));
                assign(muzzle, frame);
                name = D_006D3520;
                Bullet_create(&name, D_006D35C0, muzzle.pos.q, rotate(muzzle, negated(forward())), self->owner->id);
                name = D_006D3540;
                right = name;
                effects_playWithMatrix(&result, &right, &muzzle);
            } else {
                new (&frame) Frame(Puppet_markMatrixByName(self->owner->model, &D_00733CB0));
                assign(muzzle, frame);
                name = D_006D3560;
                Bullet_create(&name, D_006D35C0, muzzle.pos.q, rotate(muzzle, negated(forward())), self->owner->id);
                name = D_006D3580;
                left = name;
                effects_playWithMatrix(&result, &left, &muzzle);
            }
            Vec position = self->owner->model->position;
            /* matching device: read both halves of the name before storing them, around the side change. */
            Vec lo = D_006D35A0.lo;
            self->side ^= 1;
            Vec hi = D_006D35A0.hi;
            name.lo = lo;
            name.hi = hi;
            shieldRobot_playSound(&name, position, 1.0f);
        }
        self->interval = 0.1f;
    }
    self->duration -= game_pictureTime;
    if (self->duration < 0.0f) {
        enemy_ActionMachine_dispatch(task, 2);
        self->duration = 3.0f;
        self->interval = 0.1f;
    }
    return 0;
}
