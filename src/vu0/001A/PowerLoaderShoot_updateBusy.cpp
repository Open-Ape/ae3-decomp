/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name { Vec lo, hi; };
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

/* Layouts inferred from the joint lookup, the aim limits and the two timers. */
struct Model;
struct Owner {
    u8 pad[0x10];
    u8 target[4];
    s32 id;
    u8 pad18[0x18];
    Model *model;
    u8 pad34[0x704 - 0x34];
    f32 angle;
    u8 pad708[4];
    s32 joint;
};
struct Turret {
    void *unused;
    Owner *owner;
    f32 duration, interval;
    s32 side;
};

extern "C" {
extern f32 game_pictureTime;
extern const Name D_006D2E90, D_006D2EB0;
extern const char D_006D2ED0[];
extern Name D_00733650, D_00733670, D_00733930;
s32 enemy_ActionMachine_dispatch(void *, s32);
Vec PowerLoader_getPlayerPoint(void *);
void Bullet_create(const Name *, const char *, u128, Vec, s32);
s32 Puppet_isOnScreen(Model *, s32);
Matrix *Puppet_getMatrix(Model *);
Matrix *Puppet_getNodeMatrices(Model *);
void Puppet_setOptions(Model *, const Name *, s32, s32);
Matrix Puppet_markMatrixByName(Model *, const Name *);
Matrix *Matrix_invert(Matrix *, const Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix result;
    Matrix_multiply(&result, &a, &b);
    return result;
}

static inline Matrix inverse(const Matrix &m)
{
    Matrix result;
    return *Matrix_invert(&result, &m);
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

static inline Vec right()
{
    Vec v;
    /* matching device: the two masked writes define all four lanes before use. */
    asm("" : "=j"(v));
    v = __builtin_mips5900_vsub(14, unit, unit, v);
    return __builtin_mips5900_vaddbc(1, unit, unit, 8, v);
}

static inline Vec negated(Vec a)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, a, zero);
}

/* Adjusts aim with a 45-degree limit on either side, alternates guns at 0.1-second intervals while on screen and
 * requests completion when the burst expires. */
extern "C" s32 PowerLoaderShoot_updateBusy(Turret *self, void *task)
{
    Matrix m;
    Model *model = self->owner->model;
    Matrix *world = Puppet_getMatrix(model);
    Matrix *bones = Puppet_getNodeMatrices(model);
    Matrix inv = inverse(*world * bones[self->owner->joint]);
    m = inv;
    u128 flat = withY(transform(m, PowerLoader_getPlayerPoint(self->owner->target)), 0.0f);
    f32 distance = __builtin_sqrtf(dot((Vec)flat, (Vec)flat));
    if (distance > 1e-10f)
        flat = scale((Vec)flat, 1.0f / distance);
    f32 side = dot((Vec)flat, right());
    if (__builtin_fabsf(side) > 0.1f) {
        Owner *owner = self->owner;
        f32 step = game_pictureTime;
        f32 angle = owner->angle;
        f32 next = angle + (side < 0.0f ? step * -2.0f : step * 2.0f);
        angle = next;
        angle = angle >? -0.7853981853f;
        angle = angle <? 0.7853981853f;
        owner->angle = angle;
    }

    self->interval -= game_pictureTime;
    if (self->interval <= 0.0f) {
        if (Puppet_isOnScreen(model, 0)) {
            Matrix muzzle;
            if (self->side) {
                Matrix frame = Puppet_markMatrixByName(self->owner->model, &D_00733650);
                /* matching device: read the position before the copy, so it reaches the call in a2. */
                u128 pos = frame.pos.q;
                muzzle = frame;
                /* matching device: copy the name through a pointer to order the two loads and stores. */
                const Name *key = &D_006D2E90;
                Name bullet = *key;
                Vec dir = rotate(muzzle, right());
                Bullet_create(&bullet, D_006D2ED0, pos, dir, self->owner->id);
            } else {
                Matrix frame = Puppet_markMatrixByName(self->owner->model, &D_00733670);
                muzzle = frame;
                /* matching device: copy the name through a pointer, as above. */
                const Name *key = &D_006D2EB0;
                Name bullet = *key;
                Vec dir = rotate(muzzle, negated(right()));
                Bullet_create(&bullet, D_006D2ED0, muzzle.pos.q, dir, self->owner->id);
            }
            self->side ^= 1;
        }
        self->interval = 0.1f;
    }
    self->duration -= game_pictureTime;
    if (self->duration < 0.0f) {
        Puppet_setOptions(self->owner->model, &D_00733930, 0, 0);
        enemy_ActionMachine_dispatch(task, 2);
        self->duration = 2.0f;
        self->interval = 0.1f;
    }
    return 0;
}
