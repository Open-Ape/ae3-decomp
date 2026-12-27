// drawDebugSphere: when debug drawing is on (isDebugDisplayOn or D_006999B8), draws a box of the given size at pos
// (w set to 1) in one colour.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

register v4sf vz asm("vf0");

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

/* A scope object with an empty destructor: the last call stays a call and returns here. */
struct Scope {
    ~Scope() {}
};

/* v with its w lane set to 1.0f (the game's ppacw/prot3w/pcpyld helper). */
static inline v4si SetW1(v4si v)
{
    v4si u;
    __asm__("ppacw %0,%1,%2" : "=r"(u) : "r"(1.0f), "r"(v));
    u = __builtin_mips5900_prot3w(u);
    return (v4si)__builtin_mips5900_pcpyld((v2di)u, (v2di)v);
}

struct Matrix {
    v4sf x, y, z;
    v4sf w;
    Matrix() throw();
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

extern "C" {
Matrix *Matrix_multiply(Matrix *dst, const Matrix *a, const Matrix *b) throw();
s128 simd_Vector_make(f32, f32, f32, f32) throw();
s32 isDebugDisplayOn(void) throw();
void DbgDraw_addSphereWithMatrix(DbgDraw *, const Matrix *, v4si, s32) throw();
}
extern s32 D_006999B8;

static inline Matrix Translate(v4si t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = (v4sf)r0;
    m.y = (v4sf)r1;
    m.z = (v4sf)r2;
    return Matrix(m);
}

/* A scale matrix: the diagonal of (k, k, k) and w = 1. */
static inline Matrix Scale(f32 k)
{
    Matrix m;
    v4sf s = (v4sf)simd_Vector_make(k, k, k, 0.0f);
    m.x = __builtin_mips5900_vsub(14, s, s, s);
    m.y = __builtin_mips5900_vsub(13, s, s, s);
    m.z = __builtin_mips5900_vsub(11, s, s, s);
    v4sf w = vz;
    m.w = w;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

extern "C" void drawDebugSphere(v4si pos, v4si color, f32 size)
{
    Scope scope;
    if (isDebugDisplayOn() == 0 && D_006999B8 == 0)
        return;
    Matrix m = Translate(SetW1(pos)) * Scale(size);
    DbgDraw_addSphereWithMatrix(&GetD_0072C6E0(), &m, color, 0);
}
