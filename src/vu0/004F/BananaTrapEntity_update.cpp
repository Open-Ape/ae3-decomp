/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
// BananaTrapEntity_update: per-frame step of a thrown object. Counts its life down, blinks it near the end, moves it
// under its acceleration, bounces it off walls and lays it flat on ground that is level enough.
#include "game/entity/BananaTrapEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 Vec(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

static inline f32 GetX(u128 v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Mul(v4sf a, f32 b) { return __builtin_mips5900_vmulf(15, a, b, a); }

static inline v4sf Cross(v4sf a, v4sf b)
{
    v4sf acc = __builtin_mips5900_vopmula(a, b);
    return __builtin_mips5900_vopmsub(acc, b, a);
}

static inline f32 Dot(const u128 &a, const u128 &b)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, F(a), F(b), d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(Q(d));
}

static inline f32 Length(const u128 &v) { return __builtin_sqrtf(Dot(v, v)); }

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, u128);
u128 func_0044C3C8(u128, f32);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix Rotation(u128 q)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, q));
}

static inline u128 Between(u128 from, u128 to)
{
    v4sf axis = Cross(F(from), F(to));
    f32 d = Dot(from, to) + 1.0f;
    f32 s = __builtin_sqrtf(d + d);
    return func_0044C3C8(Q(Mul(axis, 1.0f / s)), s * 0.5f);
}

struct Lane {
    u128 *p;
    s32 i;
    u8 pad[8];
};

static inline f32 Read(const Lane &l)
{
    u128 t;
    /* matching device: select a word with the EE shift sequence. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(l.i * 4), "r"(*l.p));
    return GetX(t);
}

struct Contact {
    u128 position, normal;
    s32 unk20, unk24, surface;
    u8 found;
};

enum Phase { PHASE_FALLING, PHASE_LANDED, PHASE_SLIPPED };

extern "C" {
extern f32 D_00635488;
void Entity_kill(Entity *);
void func_0027651C(void *, s32);
void func_002782E0(void *);
void func_0029023C(Contact *, u128, u128, s32, s32, s32);
}

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" void BananaTrapEntity_update(BananaTrapEntity *self)
{
    f32 dt = D_00635488;
    self->timeLeft -= dt;
    if (self->timeLeft < 0.0f || self->finished == 1) {
        Entity_kill(self);
        return;
    }
    if (self->phase == PHASE_SLIPPED)
        self->timeLeft = self->lifetime;
    if (self->timeLeft / self->lifetime < 0.5f)
        func_0027651C(self->model, (++self->blinkFrames >> 1) & 1);

    if (self->phase == PHASE_FALLING) {
        u128 step = Q(Mul(self->velocity, dt));
        self->velocity = Add(self->velocity, Mul(self->acceleration, dt));
        u128 old = (u128)self->location;
        self->location = (simd::Vector)Q(Add(F(old), F(step)));
        Contact hit;
        func_0029023C(&hit, old, (u128)self->location, (s32)self->source, 0, 0);
        if (hit.found) {
            u128 position = hit.position;
            u128 normal = hit.normal;
            Lane up;
            up.p = &normal;
            up.i = 1;
            if (Read(up) > 0.6f) {
                *(Matrix *)self->rotation = Rotation(Between(Vec(0.0f, 1.0f, 0.0f, 0.0f), normal)) * *(Matrix *)self->rotation;
                self->phase = PHASE_LANDED;
                self->location = (simd::Vector)position;
            } else {
                self->velocity = Add(F((u128)self->velocity), Mul(Mul(F(normal), -2.0f), Dot(normal,
                                                                                             (u128 &)self->velocity)));
                (u128 &)self->velocity = Q(Mul(self->velocity, 0.6f));
                if (Length((u128 &)self->velocity) < 0.0f)
                    self->phase = PHASE_LANDED;
                else
                    self->location = Add(F(position), Mul(F((u128)self->velocity), dt));
            }
        }
    }
    func_002782E0(self->model);
}
