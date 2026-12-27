#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for VU0 math. */
typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: interleave scalar pairs before packing all four lanes. */
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4;

struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
};

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
};

inline ElemRef::operator f32() const
{
    /* matching device: retain the EE shift latency and extract the low float word. */
    u128 t;
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(p->q));
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Matrix {
    Vec4 r[4];
    Matrix();
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Vec4 operator*(const Matrix &m, Vec4 p)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), F(p.q), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), F(p.q), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), F(p.q), 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), F(p.q), 8, o);
    return Vec4(Q(o));
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 r2 = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f);
    u128 r1 = simd_Vector_make(-s, c, 0.0f, 0.0f);
    u128 r2 = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Vec4 operator+(Vec4 a, const Vec4 &b)
{
    return Vec4(Q(__builtin_mips5900_vadd(15, F(a.q), F(b.q), F(a.q))));
}

struct Parent {
    u8 pad0[0x50];
    Vec4 position, rotation;
};

struct Actor {
    u8 pad0[0x23C];
    f32 facing;
    u8 pad240[0x20];
    Vec4 position;
    u8 pad270[0x20];
    Actor *other;
    u8 pad294[0x2C];
    Parent *parent;
    u8 pad2C4[0x2D28 - 0x2C4];
    s32 event;
};

struct Name { u128 lo, hi; };
/* matching device: the nontrivial copy passes the result through a hidden pointer. */
struct Handle {
    s16 id, generation;
    Handle() {}
    Handle(const Handle &h) : id(h.id), generation(h.generation) {}
};

extern "C" {
extern const Name D_00701950, D_00701970, D_00701990, D_007019B0, D_007019D0;
void *effects_playScaled(Handle *, const Name &, u128, u128);
}

/* Shows one of five effects (two hits, blocked hit, falling down, knock-out hit) at its place in the arena and
 * remembers its number for the replay. */
extern "C" Handle ApeFistChar_showEffect(Actor *self, s32 event)
{
    Handle result;
    result.generation = result.id = -1;
    Matrix world;
    world = RotY(self->parent->rotation[1]) * RotX(self->parent->rotation[0]) *
            RotZ(self->parent->rotation[2]);

    Vec4 offset = MakeVec4(self->facing * 8.0f, 6.0f, 0.0f, 0.0f);
    Vec4 point = world * (self->position + offset) + self->parent->position;
    u128 scale = MakeVec4(0.4f, 0.4f, 0.4f, 0.0f);
    Handle handle;
    /* The five calls share a temporary and retain separate argument copies. */
    Name first, copy, second, third, fifth, fourth;
    switch (event) {
    case 1:
        scale = MakeVec4(0.8f, 0.8f, 0.8f, 0.0f);
        first = copy = D_00701950;
        effects_playScaled(&handle, first, point.q, scale);
        result = handle;
        break;
    case 2:
        second = copy = D_00701970;
        effects_playScaled(&handle, second, point.q, scale);
        result = handle;
        break;
    case 3:
        third = copy = D_00701990;
        effects_playScaled(&handle, third, point.q, scale);
        result = handle;
        break;
    case 5:
        offset = MakeVec4(self->other->facing * 8.0f, 6.0f, 0.0f, 0.0f);
        point = world * (self->other->position + offset) + self->parent->position;
        scale = MakeVec4(0.8f, 0.8f, 0.8f, 0.0f);
        fifth = copy = D_007019B0;
        effects_playScaled(&handle, fifth, point.q, scale);
        result = handle;
        break;
    case 4:
        offset = MakeVec4(self->facing * -5.0f, 0.0f, 0.0f, 0.0f);
        point = world * (self->position + offset) + self->parent->position;
        scale = MakeVec4(0.2f, 0.2f, 0.2f, 0.0f);
        fourth = copy = D_007019D0;
        effects_playScaled(&handle, fourth, point.q, scale);
        result = handle;
        break;
    }
    self->event = event;
    return result;
}
