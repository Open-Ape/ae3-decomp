#ifndef GAME_COLLISION_GEOMETRY_H
#define GAME_COLLISION_GEOMETRY_H

/*
 * What the calculations of the areas collision, camera and effects need beyond game/player/vectors.h: single numbers of a
 * vector by their index, matrices, and the lines and boxes that are drawn for debugging.
 */

#include "game/types.h"
/* vectors.h compares names with a function of the same name as name_compare.h, but with another result: it gets another name
 * here, so that a source can include both. */
#define sameName sameShortName
#include "game/player/vectors.h"
#undef sameName

extern "C" {
f32 simd_Vector_get(u128 v, s32 lane);                /* one number of a vector */
u128 simd_Vector_with(u128 v, s32 lane, f32 value);    /* the vector with another number in this lane */
u128 simd_withW(u128 v, f32 w);                  /* the vector with another w */
}

/* The same 128 bits as an integer. In the argument list of a call the compiler does not accept the cast itself. */
static inline u128 asBits(Vec v) { return (u128)v; }

/* One number of a vector that lies in memory: lane(v, 1) is y. Reading is done in place; writing calls the shared function. */
struct Lane {
    simd::Vector *const vector;
    const s32 index;

    Lane(simd::Vector *v, s32 i) : vector(v), index(i) {}
    Lane(const simd::Vector *v, s32 i) : vector((simd::Vector *)v), index(i) {}

    /* matching device: the quadword shift by 4 bytes for each lane, with the three nops that the original has here. */
    f32 at(s32 bytes) const
    {
        u128 shifted;
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(bytes), "r"(vector->quad));
        f32 value;
        /* matching device: the low word goes to the floating-point unit without a conversion. */
        asm("sll %0,%1,0" : "=r"(value) : "r"(shifted));
        return value;
    }

    operator f32() const { return at(index * 4); }

    /* The same by a call. */
    f32 get() const { return simd_Vector_get(vector->quad, index); }

    void operator=(f32 value) const { vector->quad = simd_Vector_with(vector->quad, index, value); }
    void operator=(const Lane &other) const { *this = other.get(); }

    /* Writes in place: a mask for the low word and the new value are turned to the lane together. */
    void set(f32 value) const
    {
        u128 old = vector->quad;
        VecPairs mask, word;
        s32 shift = 16 - index * 4;
        mask = (VecPairs)(u128)0xFFFFFFFF;
        /* matching device: the bits of the number as an integer word. */
        asm("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
        asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(shift));
        mask = __builtin_mips5900_pnor(mask, (VecPairs)(u128)0);
        vector->quad = (u128)__builtin_mips5900_por(__builtin_mips5900_pand((VecPairs)old, mask), word);
    }
};

static inline Lane lane(simd::Vector &v, s32 index) { return Lane(&v, index); }
static inline Lane lane(const simd::Vector &v, s32 index) { return Lane((simd::Vector *)&v, index); }

/* The rows of a matrix: the three axes and the position. */
struct Matrix {
    simd::Vector row[4];

    Matrix();       /* an empty loop; does not set anything */
    Matrix(Vec x, Vec y, Vec z, Vec position);
};

extern "C" {
/* a * b into out: a point is moved by b first, then by a. Returns out. */
Matrix *Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);
Matrix *Matrix_invert(Matrix *out, const Matrix *in);           /* the inverse */
Matrix *Matrix_fromQuaternion(Matrix *out, u128 quaternion);            /* a turn as a matrix */
Matrix *Matrix_makeView(Matrix *out, u128 eye, u128 target, u128 up); /* the view from eye to target */
f32 Vector_dot(Vec a, Vec b);                                /* x*x + y*y + z*z */
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

/* The matrix that changes nothing, and the one that only moves. Their rows are made from the constant (0, 0, 0, 1). */
static inline Matrix identity()
{
    Matrix m;
    VecPairs zero = (VecPairs)(u128)0;
    VecPairs w = __builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
    VecPairs y = __builtin_mips5900_pcpyud(w, zero);
    VecWords x = __builtin_mips5900_prot3w((VecWords)y);
    VecWords z = __builtin_mips5900_prot3w(x);
    m.row[0] = (u128)x;
    m.row[1] = (u128)y;
    m.row[2] = (u128)z;
    m.row[3] = (u128)w;
    return Matrix(m);
}

static inline Matrix translation(Vec to)
{
    Matrix m;
    VecPairs zero = (VecPairs)(u128)0;
    VecPairs w = __builtin_mips5900_pcpyud(zero, (VecPairs)__builtin_mips5900_prot3w((VecWords)vecUnit));
    VecPairs y = __builtin_mips5900_pcpyud(w, zero);
    VecWords x = __builtin_mips5900_prot3w((VecWords)y);
    VecWords z = __builtin_mips5900_prot3w(x);
    Vec position;
    position = __builtin_mips5900_vmove(7, to, position);
    position = __builtin_mips5900_vmove(8, vecUnit, position);
    m.row[3] = (u128)position;
    m.row[0] = (u128)x;
    m.row[1] = (u128)y;
    m.row[2] = (u128)z;
    return Matrix(m);
}

/* A point or direction with its own w, moved by a matrix. */
static inline Vec transform(const Matrix &m, Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, m.row[3], v, 8, r);
}

/* A point: w counts as 1. */
static inline Vec transformPoint(const Matrix &m, Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, m.row[3], vecUnit, 8, r);
}

/* A direction: the position of the matrix does not count. */
static inline Vec rotate(const Matrix &m, Vec v)
{
    Vec r;
    r = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, r);
    r = __builtin_mips5900_vmaddbc(15, r, m.row[1], v, 2, r);
    return __builtin_mips5900_vmaddbc(15, r, m.row[2], v, 4, r);
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* Draws lines, boxes and labels over the picture while the debug display is on (area debug, class DbgDraw). */
struct DbgDraw;
extern "C" void DbgDraw_construct(DbgDraw *) throw();

struct DbgDraw {
    u8 data[0x10];
    DbgDraw() { DbgDraw_construct(this); }
};

/* The one that everybody uses; made at the first call. The names of the function and of its object are those that the list of
 * symbols knows (D_0072C6E0). */
inline DbgDraw &GetD_0072C6E0()
{
    static DbgDraw s;
    return s;
}
static inline DbgDraw &debugDraw() { return GetD_0072C6E0(); }

extern "C" {
void DbgDraw_addLine(DbgDraw *, u128 from, u128 fromColor, u128 to, u128 toColor);    /* a line */
void DbgDraw_addBox(DbgDraw *, const Matrix *, u128 color, s32);     /* a cube of size 1, moved by the matrix */
void DbgDraw_addCylinder(DbgDraw *, const Matrix *, u128 color, s32);     /* a cylinder, moved by the matrix */
void DbgDraw_addSphere(DbgDraw *, u128 center, u128 color, s32, f32 radius);            /* a sphere */
void DbgDraw_addTriangle(DbgDraw *, u128 a, u128 colorA, u128 b, u128 colorB, u128 c, u128 colorC, s32);  /* a triangle */
}

#endif
