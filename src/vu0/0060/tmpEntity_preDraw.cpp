/* matching device: -mvu0-use-vf1-vf31 for the vector math. */
#include "game/entity/tmpEntity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* matching device: vf0 is the constant (0, 0, 0, 1). */
register v4sf unit asm("vf0");

struct Vec4 {
    u128 q;

    Vec4() {}
    Vec4(u128 bits) { q = bits; }
    Vec4(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: pack the scalar pairs before joining them into one quadword. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        q = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
    f32 y() const { return low((u128)__builtin_mips5900_prot3w((Words)q)); }

private:
    static f32 low(u128 v)
    {
        f32 f;
        /* matching device: extract the low word before the FPU transfer. */
        asm("sll %0,%1,0" : "=r"(f) : "r"(v));
        return f;
    }
};

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    v4sf o;
    o = __builtin_mips5900_vadd(15, (v4sf)a.q, (v4sf)b.q, o);
    return Vec4((u128)o);
}

static inline Vec4 operator*(const Vec4 &a, f32 s)
{
    v4sf o;
    o = __builtin_mips5900_vmulf(15, (v4sf)a.q, s, o);
    return Vec4((u128)o);
}

struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

/* The debug-draw context: a function-local static built by DbgDraw_construct on first use (guard D_0072C6C8). */
struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() throw();
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* Three rotation rows and a position. */
struct Frame {
    Vec4 x, y, z, w;
};

extern "C" {
void Matrix_multiply(Matrix *, const void *, const Matrix *) throw();
u128 simd_Vector_make(f32, f32, f32, f32) throw();
void collision_addBox(s32, u128, const Frame &, u128, void *, s32) throw();
void DbgDraw_addBox(DbgDraw *, const Matrix &, u128, s32) throw();
void DbgDraw_addSphereWithMatrix(DbgDraw *, const Matrix &, u128, s32) throw();
}

static inline Vec4 Make(f32 x, f32 y, f32 z, f32 w)
{
    return Vec4(simd_Vector_make(x, y, z, w));
}

/* A scale matrix: the diagonal of the size and w = 1. */
static inline Matrix Scale(Vec4 size)
{
    Matrix m;
    v4sf s = (v4sf)size.q;
    m.x = (u128)__builtin_mips5900_vsub(14, s, s, s);
    m.y = (u128)__builtin_mips5900_vsub(13, s, s, s);
    m.z = (u128)__builtin_mips5900_vsub(11, s, s, s);
    m.w = (u128)unit;
    return Matrix(m);
}

static inline Matrix operator*(const Frame &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* Moves the box to its position, passes its volume on and draws it: a box, or a sphere when round is set. */
extern "C" void tmpEntity_preDraw(tmpEntity *self)
{
    Frame frame;
    frame.x = ((Frame *)self->matrix)->x;
    frame.y = ((Frame *)self->matrix)->y;
    frame.z = ((Frame *)self->matrix)->z;
    Vec4 position = ((Frame *)self->matrix)->w;
    *(Vec4 *)&self->position = position;
    frame.w = position;
    Vec4 extent = *(Vec4 *)&self->scale;
    Vec4 size = extent * 10.0f;
    position = position + Make(0.0f, extent.y() * 5.0f, 0.0f, 0.0f);
    collision_addBox(4, position.q, frame, size.q, self, 0);
    frame.w = position;
    Vec4 color(0.2f, 0.1f, 0.5f, 1.0f);
    if (!self->round)
        DbgDraw_addBox(&GetD_0072C6E0(), frame * Scale(size), color.q, 0);
    else
        DbgDraw_addSphereWithMatrix(&GetD_0072C6E0(), frame * Scale(size * 0.5f), color.q, 0);
}
