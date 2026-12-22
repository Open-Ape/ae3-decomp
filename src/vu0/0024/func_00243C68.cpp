#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* Field names are inferred from the query setup and from the words handed back with a hit. */
struct Vec4 { u128 q; };
struct Matrix { Vec4 row[4]; };
struct Segment { Vec4 start, end; u8 pad20[4]; u8 first, second; };
struct MeshShape { u8 pad0[0x20]; Matrix matrix; };
struct Binding { u32 word[12]; };
struct SegmentQuery { Vec4 origin, delta[3]; };
struct Options;

extern "C" {
u128 func_0044BD80(u128, s32, f32);
void func_0024285C(Binding *, MeshShape *, Options *);
s32 func_003BFE60(Binding *, SegmentQuery *, Matrix *);
void func_004FE9E0(Options *, f32, s32, s32);
void func_00243C68(MeshShape *, Segment *, f32 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *);
}

struct Options {
    f32 distance;
    s32 user4;
    u8 first, second;
    s32 userC, user10, user14, user18;
    Vec4 point, normal, vertex[3];
};

/* Proxy for one lane of a vector; only the last lane is written here. */
struct Lane {
    Vec4 *const vector;
    const s32 index;
    Lane(Vec4 *v, s32 i) : vector(v), index(i) {}
    void operator=(f32 value) { vector->q = func_0044BD80(vector->q, index, value); }
};

static inline v4sf Transform(const MeshShape *shape, const Vec4 &v)
{
    v4sf t = __builtin_mips5900_vmulbc(15, F(shape->matrix.row[0].q), F(v.q), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(shape->matrix.row[1].q), F(v.q), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(shape->matrix.row[2].q), F(v.q), 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(shape->matrix.row[3].q), F(v.q), 8, t);
}

/* Tests a segment against a mesh. A hit nearer than *best stores its distance, the three corners of the triangle and
   its normal, all in world space. */
void func_00243C68(MeshShape *self, Segment *seg, f32 *best, Vec4 *a, Vec4 *b, Vec4 *c, Vec4 *normal)
{
    s32 last = 3;
    u128 start = seg->start.q;
    v4sf d = __builtin_mips5900_vsub(15, F(seg->end.q), F(start), d);
    u128 delta = Q(d);
    Options options;
    func_004FE9E0(&options, *best, seg->first, seg->second);
    Matrix matrix;
    /* matching device: the first matrix row is copied through t5. */
    register u128 row0 asm("t5") = self->matrix.row[0].q;
    matrix.row[0].q = row0;
    matrix.row[1] = self->matrix.row[1];
    matrix.row[2] = self->matrix.row[2];
    matrix.row[3] = self->matrix.row[3];
    Binding binding;
    SegmentQuery query;

    func_0024285C(&binding, self, &options);
    query.origin.q = start;
    query.delta[1].q = delta;
    query.delta[2].q = delta;
    query.delta[0].q = delta;
    func_003BFE60(&binding, &query, &matrix);

    if (options.distance < *best) {
        a->q = options.vertex[0].q;
        b->q = options.vertex[1].q;
        c->q = options.vertex[2].q;
        v4sf n = __builtin_mips5900_vmulf(15, F(options.normal.q), -1.0f, n);
        normal->q = Q(n);
        Lane(a, last) = 1.0f;
        Lane(b, last) = 1.0f;
        Lane(c, last) = 1.0f;
        Lane(normal, last) = 0.0f;
        *best = options.distance;
        a->q = Q(Transform(self, *a));
        b->q = Q(Transform(self, *b));
        c->q = Q(Transform(self, *c));
        normal->q = Q(Transform(self, *normal));
    }
}
