/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
// func_004F9A60: per-frame step of a thrown object. Counts its life down, blinks it near the end, moves it under its
// acceleration, bounces it off walls and lays it flat on ground that is level enough. Field names are inferred.
#include "common.h"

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

struct Hit {
    u128 position, normal;
    s32 unk20, unk24, surface;
    u8 found;
};

enum State { STATE_FALLING, STATE_LANDED, STATE_HELD };

struct Thrown {
    u8 pad00[0x60];
    u128 position, velocity, acceleration;
    u8 pad90[0x20];
    Matrix orientation;
    s32 source;
    u8 padF4[4];
    void *model;
    u8 finished;
    u8 padFD[3];
    f32 time, duration;
    u8 pad108[8];
    s32 blink;
    u8 pad114[4];
    s32 state;
};

extern "C" {
extern f32 D_00635488;
void func_0020AF68(Thrown *);
void func_0027651C(void *, s32);
void func_002782E0(void *);
void func_0029023C(Hit *, u128, u128, s32, s32, s32);
}

extern "C" void func_004F9A60(Thrown *self)
{
    f32 dt = D_00635488;
    self->time -= dt;
    if (self->time < 0.0f || self->finished == 1) {
        func_0020AF68(self);
        return;
    }
    if (self->state == STATE_HELD)
        self->time = self->duration;
    if (self->time / self->duration < 0.5f)
        func_0027651C(self->model, (++self->blink >> 1) & 1);

    if (self->state == STATE_FALLING) {
        u128 step = Q(Mul(F(self->velocity), dt));
        self->velocity = Q(Add(F(self->velocity), Mul(F(self->acceleration), dt)));
        u128 old = self->position;
        self->position = Q(Add(F(old), F(step)));
        Hit hit;
        func_0029023C(&hit, old, self->position, self->source, 0, 0);
        if (hit.found) {
            u128 position = hit.position;
            u128 normal = hit.normal;
            Lane up;
            up.p = &normal;
            up.i = 1;
            if (Read(up) > 0.6f) {
                self->orientation = Rotation(Between(Vec(0.0f, 1.0f, 0.0f, 0.0f), normal)) * self->orientation;
                self->state = STATE_LANDED;
                self->position = position;
            } else {
                self->velocity = Q(Add(F(self->velocity), Mul(Mul(F(normal), -2.0f), Dot(normal, self->velocity))));
                self->velocity = Q(Mul(F(self->velocity), 0.6f));
                if (Length(self->velocity) < 0.0f)
                    self->state = STATE_LANDED;
                else
                    self->position = Q(Add(F(position), Mul(F(self->velocity), dt)));
            }
        }
    }
    func_002782E0(self->model);
}
