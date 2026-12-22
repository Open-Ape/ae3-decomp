#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline v4si PackPair(f32 hi, f32 lo)
{
    u128 pair;
    /* matching device: pack two scalar lanes into the low words of each half. */
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(hi), "r"(lo));
    return (v4si)pair;
}

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    return (u128)__builtin_mips5900_ppacw(PackPair(w, z), PackPair(y, x));
}

/* Field names are inferred from the box query and from the three words handed back with a hit. */
struct Vec4 { u128 q; };
struct Matrix { Vec4 row[4]; };
struct Segment { Vec4 start, end; };
struct BoxShape {
    void *vtable;
    s32 user4, user8, userC;
    u8 pad10[0x10];
    Matrix matrix;
    Vec4 extent;
};
struct BoxQuery { Vec4 origin, delta, extent; Matrix matrix; };

extern "C" {
s32 func_003C4A10(Vec4 *, Vec4 *, Vec4 *, Matrix *, f32 *, f32 *);
void func_00242F68(BoxShape *, Segment *, f32 *, Vec4 *, Vec4 *, s32 *, s32 *, s32 *);
}

static inline v4sf Transform(const Matrix &m, v4sf v)
{
    v4sf t = __builtin_mips5900_vmulbc(15, F(m.row[0].q), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[1].q), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.row[2].q), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.row[3].q), v, 8, t);
}

static inline void ReportHit(BoxShape *self, Segment *seg, f32 *best, Vec4 *point, Vec4 *normal, s32 *user4,
    s32 *user8, s32 *userC, u128 delta, f32 t, const Matrix &rotation, const Vec4 &face)
{
    *best = t;
    v4sf step = __builtin_mips5900_vmulf(15, F(delta), t, step);
    point->q = Q(__builtin_mips5900_vadd(15, F(seg->start.q), step, step));
    normal->q = Q(Transform(rotation, F(face.q)));
    *user4 = self->user4;
    *user8 = self->user8;
    *userC = self->userC;
}

/* Tests a segment against an oriented box. When it enters (or, from inside, leaves) the box nearer than *best, the
   distance, point, face normal and the three words of the shape are stored. */
void func_00242F68(BoxShape *self, Segment *seg, f32 *best, Vec4 *point, Vec4 *normal, s32 *user4, s32 *user8,
    s32 *userC)
{
    /* matching device: the last output pointer is kept in s6; without the pin it swaps registers with another argument. */
    register s32 *userCOut asm("s6");
    asm("" : "=r"(userCOut) : "0"(userC));

    Vec4 faces[7];
    BoxQuery query;
    Matrix rotation;
    f32 enter, leave;

    faces[0].q = MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);
    faces[1].q = MakeVec4(1.0f, 0.0f, 0.0f, 1.0f);
    faces[2].q = MakeVec4(-1.0f, 0.0f, 0.0f, 1.0f);
    faces[3].q = MakeVec4(0.0f, 1.0f, 0.0f, 1.0f);
    faces[4].q = MakeVec4(0.0f, -1.0f, 0.0f, 1.0f);
    faces[5].q = MakeVec4(0.0f, 0.0f, 1.0f, 1.0f);
    faces[6].q = MakeVec4(0.0f, 0.0f, -1.0f, 1.0f);

    v4sf d = __builtin_mips5900_vsub(15, F(seg->end.q), F(seg->start.q), d);
    u128 delta = Q(d);
    query.origin = seg->start;
    query.delta.q = delta;
    /* matching device: the extent and the first matrix row are copied through s0 and v0. */
    register u128 extent asm("s0") = self->extent.q;
    query.extent.q = extent;
    register u128 row0 asm("v0") = self->matrix.row[0].q;
    u128 row1 = self->matrix.row[1].q;
    u128 row2 = self->matrix.row[2].q;
    u128 row3 = self->matrix.row[3].q;
    query.matrix.row[0].q = row0;
    query.matrix.row[1].q = row1;
    query.matrix.row[2].q = row2;
    query.matrix.row[3].q = row3;

    s32 flags = func_003C4A10(&query.origin, &query.delta, &query.extent, &query.matrix, &enter, &leave);
    if (!(flags & 0x100)) return;

    rotation.row[0].q = self->matrix.row[0].q;
    rotation.row[1].q = self->matrix.row[1].q;
    rotation.row[2].q = self->matrix.row[2].q;
    rotation.row[3].q = MakeVec4(0.0f, 0.0f, 0.0f, 1.0f);

/* The scaled index is added to the array address in this order in the original code. */
#define FACE(index) *(Vec4 *)((index) * 16 + (s32)faces)
    if (flags & 0xF) {
        if (enter < *best) {
            ReportHit(self, seg, best, point, normal, user4, user8, userCOut, delta, enter, rotation,
                FACE(flags & 0xF));
        }
    } else if (leave < *best) {
        ReportHit(self, seg, best, point, normal, user4, user8, userCOut, delta, leave, rotation,
            FACE((flags >> 4) & 0xF));
    }
}
