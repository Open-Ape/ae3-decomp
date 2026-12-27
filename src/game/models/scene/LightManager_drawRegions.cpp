/*
 * Shows the light regions of a scene, to find mistakes.
 *
 * matching device: vectors, matrices and the region have types of their own here; with those of game/models/scene.h some
 * registers come out differently.
 */

#include "game/types.h"
#include "m2c_ee_packed.h"

typedef float Floats __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

register Floats vf0 asm("vf0");

struct DebugLines;
extern "C" void DbgDraw_construct(DebugLines *) throw();

/* Draws lines for tests. */
struct DebugLines {
    u8 unknown_00[0x10];
    DebugLines() { DbgDraw_construct(this); }
};

inline DebugLines &getDebugLines()
{
    static DebugLines lines;
    return lines;
}

struct Vector;

/* One lane of a vector, by its number. */
struct Lane {
    Vector *const vector;
    s32 index;

    Lane(Vector *v, s32 i) : vector(v), index(i) {}
    operator f32() const;
};

struct Vector {
    u128 quad;

    Vector() {}
    Vector(u128 bits) { quad = bits; }
    Vector(f32 x, f32 y, f32 z, f32 w)
    {
        u128 xy, zw;
        /* matching device: packs floats that are in integer registers; there is no builtin for that. */
        asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
        quad = (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
    }
    Lane operator[](s32 i) { return Lane(this, i); }
};

inline Lane::operator f32() const
{
    u128 t;
    /* matching device: the shift by a number of bytes has no builtin; the waiting instructions are part of it. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(vector->quad));
    f32 f;
    /* matching device: a move from an integer to a float register that keeps the lower word. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

static inline Vector operator*(const Vector &a, f32 s)
{
    Floats o;
    o = __builtin_mips5900_vmulf(15, (Floats)a.quad, s, o);
    return Vector((u128)o);
}

struct Row {
    Floats floats;
};

struct Matrix {
    Row row[4];

    Matrix() throw();
    Matrix(Floats a, Floats b, Floats c, Floats d)
    {
        row[0].floats = a;
        row[1].floats = b;
        row[2].floats = c;
        row[3].floats = d;
    }
};

extern "C" {
Matrix *Matrix_multiply(Matrix *dst, const Matrix *a, const Matrix *b) throw();
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w) throw();
void DbgDraw_addBox(DebugLines *, const Matrix &, Vector, s32) throw();     /* a box */
void DbgDraw_addSphereWithMatrix(DebugLines *, const Matrix &, Vector, s32) throw();     /* a sphere */
}

/* The matrix that makes things larger. */
static inline Matrix scaling(Floats s)
{
    Matrix m;
    m.row[0].floats = __builtin_mips5900_vsub(14, s, s, s);
    m.row[1].floats = __builtin_mips5900_vsub(13, s, s, s);
    m.row[2].floats = __builtin_mips5900_vsub(11, s, s, s);
    Floats w = vf0;
    m.row[3].floats = w;
    return Matrix(m.row[0].floats, m.row[1].floats, m.row[2].floats, m.row[3].floats);
}

static inline Matrix scaling(f32 s)
{
    Matrix m;
    Floats v = (Floats)simd_Vector_make(s, s, s, 0.0f);
    m.row[0].floats = __builtin_mips5900_vsub(14, v, v, v);
    m.row[1].floats = __builtin_mips5900_vsub(13, v, v, v);
    m.row[2].floats = __builtin_mips5900_vsub(11, v, v, v);
    Floats w = vf0;
    m.row[3].floats = w;
    return Matrix(m.row[0].floats, m.row[1].floats, m.row[2].floats, m.row[3].floats);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

/* std::vector and its iterator. */
template <class P, class T> struct Place {
    P place;

    explicit Place(const P &place) : place(place) {}
    const P &base() const { return place; }
    T &operator*() const { return *place; }
    Place operator+(const s32 &count) const { return Place(place + count); }
};

template <class P, class T> static inline s32 operator-(const Place<P, T> &a, const Place<P, T> &b)
{
    return a.base() - b.base();
}

template <class T> struct List {
    void *allocator;
    T *start;
    T *finish;
    T *limit;

    Place<T *, T> begin() { return Place<T *, T>(start); }
    Place<const T *, const T> begin() const { return Place<const T *, const T>(start); }
    Place<const T *, const T> end() const { return Place<const T *, const T>(finish); }
    u32 size() const { return u32(end() - begin()); }
    T &operator[](u32 index) { return *(begin() + index); }
};

/* Scene::LightManager and its LightRegion of game/models/scene.h. */
struct LightRegion {
    enum Shape { BOX = 0, SPHERE = 1 };

    Matrix matrix;          /* 0x00: from the region into the world */
    Vector size;            /* 0x40: half the edges of a box, or the radius in the first lane */
    Vector high, low;       /* 0x50 */
    s32 shape;              /* 0x70 */
    s32 light;              /* 0x74 */
};

struct LightManager {
    u8 unknown_00[0x50];
    List<LightRegion> regions;      /* 0x50 */
};

/* Draws the boxes and the spheres in yellow. Regions without a border are not drawn. */
extern "C" void LightManager_drawRegions(LightManager *self)
{
    for (u32 i = 0; i < self->regions.size(); i++) {
        if (self->regions[i].shape == LightRegion::BOX) {
            LightRegion &region = self->regions[i];
            DbgDraw_addBox(&getDebugLines(), region.matrix * scaling((Floats)(region.size * 2.0f).quad), Vector(1.0f, 1.0f, 0.0f, 0.0f), 0);
        }
        if (self->regions[i].shape == LightRegion::SPHERE) {
            LightRegion &region = self->regions[i];
            DbgDraw_addSphereWithMatrix(&getDebugLines(), region.matrix * scaling(region.size[0]), Vector(1.0f, 1.0f, 0.0f, 0.0f), 0);
        }
    }
}
