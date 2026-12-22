/* matching device: -mvu0-use-vf1-vf31 is the flag set of the neighbouring functions of this class. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 holds the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Vec4;

/* A reference to one lane of a vector. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
    void operator=(f32 value) const;
};

struct Vec4 {
    Vec q;
    Vec4() {}
    Vec4(Vec v) { q = v; }
    Lane operator[](s32 i) { return Lane(this, i); }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Rows {
    v4si x, y, z;
    Vec w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Name { u128 a, b; };

struct Part {
    u8 pad[0xE0];
    Name bone;
    u8 pad100[0xA0];
    f32 radius;
    u8 pad1A4[0x14];
    f32 volume;
    f32 bounce;
    f32 scale;
};

struct Hit {
    Vec4 point;
    Vec4 normal;
    u8 pad20[0xC];
    u8 hit;
};

struct Obj {
    u8 pad[0x60];
    Vec4 position, previous, velocity, acceleration;
    u8 padA0[0x10];
    u128 rotation;
    Vec4 tint;
    f32 timer;
    Part *part;
    u8 padD8[0x20];
    u8 stopped;
    u8 padF9[3];
    void *model;
    u16 effect[2];
};

extern "C" {
extern f32 D_00635488;
f32 func_0036DA14(f32);
/* matching device: the matched definition takes the model as a word. */
void func_0026AF80(void *, s32);
/* matching device: the matched definition takes the model as a word. */
void func_0026AF54(void *, f32);
/* matching device: the matched definition takes the model as a word and the colour as a quadword. */
void func_0026AF28(void *, Vec);
void func_0020C0F8(f32, f32, f32, f32);
u128 func_0044BD80(u128, s32, f32);
void func_0028FFB0(Hit *, Vec, Vec, s32, f32, s32, s32);
s32 func_001651E4(u16 *);
void *func_001652A8(u16 *);
void *func_00268AA4(void *);
/* matching device: the matched definition takes plain words for these arguments. */
s32 func_002564AC(void *, const Name *, Matrix *);
void func_0015DF6C(void *, const Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_00441F40(Rows *);
Vec *func_00441F70(Matrix *, const Matrix *, const Matrix *);
/* matching device: the matched definition takes the diagonal as a float vector. */
Matrix *func_004585E0(Matrix *, u128);
/* matching device: the matched definition takes the rotation as a float vector. */
Matrix *func_00359E74(Matrix *, u128);
}

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}
inline void Lane::operator=(f32 value) const { vector->q = (Vec)func_0044BD80((u128)vector->q, index, value); }

static inline f32 Get(Vec4 v, s32 i) { return v[i]; }

/* matching device: pack a pair of scalar words. */
static inline v4si Pair(f32 a, f32 b)
{
    v4si pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(b), "r"(a));
    return pair;
}

static inline Vec Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy = Pair(x, y);
    v4si zw = Pair(z, w);
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: replace w with one while preserving the other three lanes. */
static inline Vec Point(v4si v)
{
    v4si tmp;
    asm("ppacw %0,%1,%2" : "=r"(tmp) : "r"(1.0f), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (Vec)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

static inline Vec Mul(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline f32 Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(d));
    return f;
}

/* matching device: min.s and max.s as one-instruction helpers, which fixes the operand order of the clamp. */
static inline f32 Larger(f32 a, f32 b)
{
    f32 r;
    asm("max.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline f32 Smaller(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)unit));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (v4si)r1;
    m.z = r2;
    return Rows(m);
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix Scale(f32 s)
{
    Matrix m;
    return Matrix(*func_004585E0(&m, (u128)func_0044BD3C(s, s, s, 0)));
}

static inline Matrix Rotate(u128 direction)
{
    Matrix m;
    return Matrix(*func_00359E74(&m, direction));
}

/* Moves a bouncing object, blinks it near the end of its life and places its effect. */
extern "C" void func_004F7AE8(Obj *self)
{
    f32 dt = D_00635488;
    self->timer -= dt;
    if (self->timer <= 0.5f && self->model) {
        f32 level = Smaller(Larger(func_0036DA14(self->timer * 62.83184433f), 0.0f), 1.0f);
        /* matching device: the packed colour is kept in s1. */
        register Vec white asm("s1") = Pack(1.0f, 0.0f, 0.0f, 1.0f);
        func_0026AF80(self->model, 1);
        func_0026AF54(self->model, level);
        func_0026AF28(self->model, Point((v4si)white));
        f32 volume = self->part->volume;
        func_0020C0F8(volume, 4.0f, 0.2f, 0.0f);
    }
    if (!self->stopped) {
        self->position[3] = 1.0f;
        self->velocity[3] = 0.0f;
        Hit hit;
        f32 radius = self->part->radius;
        Vec v = self->velocity.q;
        Vec step = Mul(v, dt);
        Vec from = self->position.q;
        /* matching device: the velocity stays live until the start point is loaded (unused operand). */
        asm("" : "+j"(from) : "j"(v));
        /* matching device: the last argument is cleared after the radius is loaded (unused operand). */
        register s32 none asm("t1");
        asm("move %0,$0" : "=r"(none) : "f"(radius));
        func_0028FFB0(&hit, from, Add(from, step), 0, radius, 0, none);
        if (hit.hit) {
            f32 bounce = self->part->bounce;
            f32 d = Dot(hit.normal.q, self->velocity.q);
            f32 w = Get(hit.point, 3);
            f32 rest = 1.0f - w;
            self->position.q = Add(self->position.q, Mul(Mul(self->velocity.q, rest), dt));
            self->velocity.q = Mul(Add(self->velocity.q, Mul(hit.normal.q, d * -2.0f)), bounce);
            if (__builtin_sqrtf(Dot(self->velocity.q, self->velocity.q)) < 5.0f) {
                self->stopped = 1;
                return;
            }
            self->tint.q = Pack(0.0f, 0.0f, 0.0f, 1.0f);
            self->position.q = Add(self->position.q, Mul(Mul(self->velocity.q, w), dt));
        }
        Vec p = self->position.q;
        self->previous.q = p;
        self->position.q = Add(p, Mul(self->velocity.q, dt));
        self->velocity.q = Add(self->velocity.q, Mul(self->acceleration.q, dt));
        if (func_001651E4(self->effect)) {
            Matrix m;
            void *skeleton = func_00268AA4(self->model);
            Name bone = self->part->bone;
            if (!func_002564AC(skeleton, &bone, &m))
                m = Translate((u128)self->position.q) * Rotate(self->rotation) * Scale(self->part->scale);
            func_0015DF6C(func_001652A8(self->effect), &m);
        }
    }
}
