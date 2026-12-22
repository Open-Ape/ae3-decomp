/* matching device: -Os -G0 -mvu0-use-vf1-vf31 for the VU0 builtins. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: read the constant VU0 vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

struct Matrix {
    u128 r[4];
    Matrix();
};

struct Rows {
    v2di x, y, z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

struct Diagonal {
    v4sf x, y, z, w;
};

struct DebugDraw;

extern "C" {
void func_00441F40(void *) throw();
v4sf *func_00441F70(Matrix *, const void *, const void *) throw();
void func_002478EC(DebugDraw *) throw();
void func_00247C1C(DebugDraw *, const Matrix *, v4si, s32) throw();           /* box */
void func_00247CAC(DebugDraw *, v4sf, v4sf, v4si, s32, f32) throw();          /* capsule */
void func_00247D3C(DebugDraw *, v4si, v4si, s32, f32) throw();                /* sphere */
}
extern v4si D_00649110; /* the debug colour */

inline Matrix::Matrix() { func_00441F40(this); }

/* The debug-draw context, built on first use (guard D_0072C6C8). */
struct DebugDraw {
    u8 data[0x10];
    DebugDraw() { func_002478EC(this); }
};

inline DebugDraw &GetD_0072C6E0()
{
    static DebugDraw s;
    return s;
}

static inline Rows Translate(u128 t)
{
    Rows m;
    func_00441F40(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di zero = (v2di)(__int128_t)0;
    v2di last = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di y = __builtin_mips5900_pcpyud(last, zero);
    v4si x = __builtin_mips5900_prot3w((v4si)y);
    v4si z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (v2di)x;
    m.y = y;
    m.z = (v2di)z;
    return Rows(m);
}

struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
    ScaleMatrix &scale(v4sf s)
    {
        v4sf z = __builtin_mips5900_vsub(11, s, s, s);
        v4sf x = __builtin_mips5900_vsub(14, s, s, s);
        s = __builtin_mips5900_vsub(13, s, s, s);
        r[1] = s;
        r[0] = x;
        r[2] = z;
        r[3] = vz;
        return *this;
    }
};

static inline Diagonal Scale(u128 v)
{
    ScaleMatrix m;
    Diagonal t;
    func_00441F40(&m);
    t.w = vz;
    m.scale((v4sf)v);
    t.x = m.r[0];
    t.y = m.r[1];
    t.z = m.r[2];
    return t;
}

template <class A, class B> static inline Matrix Multiply(const A &a, const B &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

struct Shape {
    u8 pad[4];
    f32 radius;     /* 0x04 */
    u8 pad8[8];
    u128 position;  /* 0x10 */
    u128 direction; /* 0x20 */
    u128 size;      /* 0x30 */
    u128 rotation[4]; /* 0x40 */
    s32 kind;       /* 0x80 */
};

extern "C" void func_001097E8(Shape *s);

/* Draws a collision shape in the debug colour: a box, a sphere or a capsule. */
void func_001097E8(Shape *s)
{
    DebugDraw &draw = GetD_0072C6E0();
    switch (s->kind) {
    case 0: {
        Matrix m = Multiply(Multiply(Translate(s->position), s->rotation), Scale(s->size));
        func_00247C1C(&draw, &m, D_00649110, 0);
        break;
    }
    case 1:
        func_00247D3C(&draw, (v4si)s->position, D_00649110, 0, s->radius);
        break;
    case 2: {
        v4sf from = (v4sf)s->position;
        v4sf to = __builtin_mips5900_vadd(15, from, (v4sf)s->direction, from);
        func_00247CAC(&draw, from, to, D_00649110, 0, s->radius);
        break;
    }
    }
}
