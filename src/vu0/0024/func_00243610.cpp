#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* matching device: ppacw asm builds the vector constant in GPRs as retail does */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Field names are inferred from the query setup and from the words handed back with a hit. */
struct Vec4 { u128 q; };
struct Matrix { Vec4 row[4]; };
struct Segment { Vec4 start, end; u8 pad20[4]; u8 first, second; };
struct MeshShape { u8 pad0[0x20]; Matrix matrix; };
struct Binding { u32 word[12]; };
struct SegmentQuery { Vec4 origin, delta[3]; };
struct Options;

extern "C" {
u128 func_0044BD3C(f32, f32, f32, f32);
u128 func_0044BD80(u128, s32, f32);
void func_00242734(Binding *, MeshShape *, Options *);
s32 func_003BFE60(Binding *, SegmentQuery *, Matrix *);
void func_00243610(MeshShape *, Segment *, f32 *, Vec4 *, Vec4 *, s32 *, s32 *, s32 *);
}

struct Options {
    f32 distance;
    s32 user4;
    u8 first, second;
    s32 userC, user10, user14, user18;
    Vec4 point, normal;
    Options(f32 d, s32 a, s32 b) : distance(d), first(a), second(b)
    {
        point.q = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        normal.q = func_0044BD3C(1.0f, 0.0f, 0.0f, 1.0f);
    }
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

static inline v4sf Transform(const Matrix &m, const Vec4 &v)
{
    v4sf t = __builtin_mips5900_vmulbc(15, F(m.row[0].q), F(v.q), 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[1].q), F(v.q), 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[2].q), F(v.q), 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.row[3].q), F(v.q), 8, t);
}

/* Tests a segment against a mesh. A hit nearer than *best stores its distance, world point and normal, and the
   optional user words. */
void func_00243610(MeshShape *self, Segment *seg, f32 *best, Vec4 *point, Vec4 *normal, s32 *userA, s32 *userB,
    s32 *userC)
{
    s32 last = 3;
    u128 start = seg->start.q;
    v4sf d = __builtin_mips5900_vsub(15, F(seg->end.q), F(start), d);
    u128 delta = Q(d);
    Options options(*best, seg->first, seg->second);
    Matrix matrix = self->matrix;
    Binding binding;
    SegmentQuery query;

    func_00242734(&binding, self, &options);
    query.origin.q = start;
    query.delta[1].q = delta;
    query.delta[2].q = delta;
    query.delta[0].q = delta;
    func_003BFE60(&binding, &query, &matrix);

    f32 distance = options.distance;
    /* matching device: extra uses so that best and last get s6 and s7. */
    asm("" : "+f"(distance) : "r"(last), "r"(best));
    if (distance < *best) {
        point->q = options.point.q;
        v4sf n = __builtin_mips5900_vmulf(15, F(options.normal.q), -1.0f, n);
        normal->q = Q(n);
        Lane(point, last) = 1.0f;
        Lane(normal, last) = 1.0f;
        *best = options.distance;
        point->q = Q(Transform(self, *point));

        Matrix rotation = self->matrix;
        rotation.row[3].q = MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);
        normal->q = Q(Transform(rotation, *normal));

        if (userA) *userA = options.userC;
        if (userB) *userB = options.user14;
        if (userC) *userC = options.user4;
    }
}
