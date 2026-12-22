#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

inline void *operator new(unsigned int, void *p) throw() { return p; }

struct Vec4 { u128 q; };
struct Matrix { Vec4 row[4]; };

template <class T> struct Iterator {
    T *current;
    explicit Iterator(T *const &p) : current(p) {}
};

template <class T> struct Vector {
    T *first, *last, *limit;
    u32 size() const { return last - first; }
    Iterator<T> end() { return Iterator<T>(last); }
};

/* A mesh vertex: the position fills three lanes and the attribute word the fourth. Its low byte is a group mask. */
struct Vertex {
    f32 x, y, z;
    u32 attribute;
    const u128 &quad() const { return *(const u128 *)this; }
};
struct Triangle { u16 corner[3]; };
struct Shape { u8 pad0[0x2C]; Vertex *vertices; };
struct Part { u8 pad0[8]; Shape *shape; };
struct Resource { u8 pad0[0x18]; Part *parts; };
/* Receives the triangles of a mesh in world space. */
struct Collector {
    Matrix matrix;
    Vector<Vec4> *points, *normals;
    Vector<u32> *attributes;
    u8 pad4C[5];
    u8 excludedGroups;
};
struct Binding { Resource *resource; u32 pad4[5]; Collector *target; };

extern "C" {
void func_00462EF0(Vector<Vec4> *, const Vec4 &);
void func_004630C8(Vector<Vec4> *, Iterator<Vec4>, const Vec4 &);
void func_004FE580(Vector<u32> *, Iterator<u32>, const u32 &);
s32 func_00242340(Binding *, s32, Triangle *);
}

static inline v4sf TransformPoint(const Matrix &m, v4sf v)
{
    /* matching device: vf0.w supplies the constant one. */
    register v4sf unit asm("vf0");
    v4sf t = __builtin_mips5900_vmulbc(15, F(m.row[0].q), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[1].q), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[2].q), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.row[3].q), unit, 8, t);
}

static inline v4sf Rotate(const Matrix &m, v4sf v)
{
    v4sf t = __builtin_mips5900_vmulbc(15, F(m.row[0].q), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[1].q), v, 2, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.row[2].q), v, 4, t);
}

static inline v4sf Normalize(v4sf v)
{
    /* matching device: vf0.w supplies the constant one. */
    register v4sf unit asm("vf0");
    v4sf d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

static inline v4sf Cross(v4sf a, v4sf b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* The first point is appended in place; the later ones call the shared copy, func_00462EF0. */
static inline void PushBack(Vector<Vec4> *v, const Vec4 &x)
{
    if (v->last != v->limit) {
        new (v->last) Vec4(x);
        ++v->last;
    } else
        func_004630C8(v, v->end(), x);
}

static inline void PushBack(Vector<u32> *v, const u32 &x)
{
    if (v->last != v->limit) {
        new (v->last) u32(x);
        ++v->last;
    } else
        func_004FE580(v, v->end(), x);
}

/* Mesh query callback: adds one triangle to the collector. The part number is in the upper half of index. Returns 0
   once more than 128 triangles are held, which ends the query. */
s32 func_00242340(Binding *self, s32 index, Triangle *tri)
{
    Collector *out = self->target;
    if (out->normals->size() > 128) return 0;

    Vertex *vertices = self->resource->parts[index >> 16].shape->vertices;
    Vertex *corner = &vertices[tri->corner[0]];
    u32 *attribute = &corner->attribute;
    if (!(out->excludedGroups & *(u8 *)attribute)) {
        u128 a = corner->quad();
        u128 b = vertices[tri->corner[1]].quad();
        u128 c = vertices[tri->corner[2]].quad();

        Vec4 first, second, third, normal;
        first.q = Q(TransformPoint(out->matrix, F(a)));
        PushBack(out->points, first);
        second.q = Q(TransformPoint(out->matrix, F(b)));
        func_00462EF0(out->points, second);
        third.q = Q(TransformPoint(out->matrix, F(c)));
        func_00462EF0(out->points, third);

        v4sf ac = __builtin_mips5900_vsub(15, F(a), F(c), ac);
        v4sf ab = __builtin_mips5900_vsub(15, F(a), F(b), ab);
        normal.q = Q(Normalize(Rotate(out->matrix, Cross(ac, ab))));
        func_00462EF0(out->normals, normal);

        u32 value = (*attribute >> 8) & 0xFFFF;
        PushBack(out->attributes, value);
    }
    return 1;
}
