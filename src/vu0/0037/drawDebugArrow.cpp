// drawDebugArrow: when debug drawing is on (isDebugDisplayOn or D_006999B8), draws a shape placed at `to`, turned to the
// direction from `from` to `to`, stretched along Z by their distance and scaled by `size`, in one colour.
#include "m2c_ee_packed.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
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

struct Matrix {
    s128 r[4];
};

struct Rows {
    v4si x;
    s128 y;
    v4si z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m)
    {
        x = m.x; y = m.y; z = m.z; w = m.w;
        /* matching device: no code; ties the copied rows to the source row so the stores keep the retail order */
        asm("" : "+m"(const_cast<Rows &>(m).w), "+m"(x), "+m"(y), "+m"(w));
    }
};

extern "C" {
extern s32 D_006999B8;
s32 isDebugDisplayOn(void) throw();
void Matrix_construct(void *) throw();
void Matrix_multiply(Matrix *, const void *, const void *) throw();
const Matrix *Matrix_fromQuaternion(Matrix *, s128) throw();
s128 simd_withW(s128, f32) throw();
void DbgDraw_addArrow(DbgDraw *, const Matrix &, s128) throw();
}

static inline Rows Translate(s128 t)
{
    Rows m;
    Matrix_construct(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di zero = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(zero, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, zero);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.y = (s128)r1;
    m.x = (v4si)r0;
    m.z = (v4si)r2;
    m.w = w;
    return Rows(m);
}

static inline Matrix Rotate(s128 q)
{
    Matrix m;
    Matrix_construct(&m);
    return Matrix(*Matrix_fromQuaternion(&m, q));
}

struct ScaleRows {
    v4sf r[4];
    ScaleRows() {}
    ScaleRows(const ScaleRows &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = vz; }
};

static inline ScaleRows Scale(s128 value)
{
    ScaleRows m;
    Matrix_construct(&m);
    v4sf v = (v4sf)value;
    m.r[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.r[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.r[2] = __builtin_mips5900_vsub(11, v, v, v);
    ScaleRows result = m;
    result.r[3] = vz;
    m.r[3] = vz;
    return result;
}

template <class A, class B> static inline Matrix operator*(const A &a, const B &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline s128 Sub(s128 a, s128 b)
{
    v4sf r;
    r = __builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, r);
    return (s128)r;
}

static inline v4sf Dot(s128 x, s128 y)
{
    v4sf b;
    b = __builtin_mips5900_vmul(15, (v4sf)x, (v4sf)y, b);
    b = __builtin_mips5900_vaddbc(11, b, b, 2, b);
    b = __builtin_mips5900_vaddbc(15, b, b, 4, b);
    return b;
}

static inline f32 GetX(v4sf v)
{
    f32 x;
    /* matching device: moves the first lane out of the 128-bit register. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 Length(s128 v)
{
    v4sf b;
    b = __builtin_mips5900_vmul(15, (v4sf)v, (v4sf)v, b);
    b = __builtin_mips5900_vaddbc(11, b, b, 2, b);
    b = __builtin_mips5900_vaddbc(15, b, b, 4, b);
    return __builtin_sqrtf(GetX(b));
}

static inline s128 Normalize(s128 v)
{
    v4sf b;
    b = __builtin_mips5900_vmul(15, (v4sf)v, (v4sf)v, b);
    b = __builtin_mips5900_vaddbc(11, b, b, 2, b);
    b = __builtin_mips5900_vaddbc(15, b, b, 4, b);
    b = __builtin_mips5900_vmulf(15, (v4sf)v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, b, 1)), b);
    return (s128)b;
}

static inline s128 Arc(s128 a, s128 b)
{
    v4sf axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula((v4sf)a, (v4sf)b), (v4sf)b, (v4sf)a);
    f32 dot = GetX(Dot(a, b));
    f32 root = __builtin_sqrtf((dot + 1.0f) * 2.0f);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / root, axis);
    return simd_withW((s128)axis, root * 0.5f);
}

extern "C" void drawDebugArrow(s128 from, s128 to, s128 color, s128 size)
{
    Scope scope;
    if (isDebugDisplayOn() == 0 && D_006999B8 == 0)
        return;
    DbgDraw &d = GetD_0072C6E0();
    Matrix m = Translate((s128)to)
        * Rotate(Arc((s128)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f), Normalize(Sub((s128)to, (s128)from))))
        * Scale(m2c_ee_vec4_bits(1.0f, 1.0f, Length(Sub((s128)to, (s128)from)), 0.0f)) * Scale((s128)size);
    DbgDraw_addArrow(&d, m, color);
}
