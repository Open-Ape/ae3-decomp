#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for the joint transforms. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: form the two pairs in integer registers before the final vector pack. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Vec xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* matching device: vf0 supplies the zero lanes and homogeneous coordinate. */
register Vec unit asm("vf0");

namespace {
/* The source and destination models share 64-byte joint matrices. */
struct Matrix {
    union {
        Vec row[4];
        u128 q[4];
    };
};
struct Name { u128 a, b; };
struct Skeleton { u8 pad[0xC4]; s32 count; };
struct Owner { u8 pad[0xFC]; Skeleton *skeleton; };
}

extern "C" {
extern const Name D_006FFBB0, D_006FFBD0, D_006FFBF0, D_006FFC10, D_006FFC30, D_006FFC50;
void func_00441F40(Matrix *);
/* matching device: matrix pointers instead of vector pointers. */
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
/* matching device: matrix pointers instead of vector pointers. */
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix *func_00359E74(Matrix *, Vec);
Matrix *func_002764AC(void *);
/* matching device: the returned word is used as a matrix pointer. */
Matrix *func_002764E4(void *);
Matrix *func_0023CDB4(Skeleton *);
Matrix *func_00275FF8(void *);
s32 func_00276380(void *, const Name *, s32);
s32 func_00267F8C(Owner *, const Matrix *);
/* matching device: the returned word is used as a name pointer. */
const Name *func_0023C180(Skeleton *, s32);
s32 func_0023C194(Skeleton *, const Name *, s32);
/* matching device: the quadword is typed as a float vector. */
Vec func_0044C3C8(Vec, f32);
void func_0023CF80(Skeleton *);
}

static inline Vec Normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, q, d);
    return d;
}

static inline Vec Cross(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return __builtin_mips5900_vmulbc(8, unit, unit, 1, v);
}

static inline f32 Low(u128 v)
{
    f32 value;
    /* matching device: extract the low word as a float. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

static inline void Multiply(Matrix &out, const Matrix &a, const Matrix &b)
{
    func_00441F40(&out);
    func_00441F70(&out, &a, &b);
}

static inline Vec Transform(const Matrix &m, Vec p)
{
    Vec t = __builtin_mips5900_vmulbc(15, m.row[0], p, 1, p);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, m.row[3], p, 8, t);
}

static inline Vec Scale(Vec v, f32 k)
{
    return __builtin_mips5900_vmulf(15, v, k, v);
}

static inline f32 Dot(Vec a, Vec b)
{
    Vec v = __builtin_mips5900_vmul(15, a, b, a);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    return Low((u128)v);
}

static inline Vec UnitY()
{
    Vec y = __builtin_mips5900_vsub(13, unit, unit, y);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, y);
}

static inline Vec ZeroZ(Vec v)
{
    Pair high = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    Words pair;
    /* matching device: retain W while clearing Z in the upper half. */
    asm("pextlw %0,%1,%2" : "=r"(pair) : "r"(0.0f), "r"(high));
    return (Vec)__builtin_mips5900_pcpyld((Pair)__builtin_mips5900_prot3w(pair), (Pair)v);
}

static inline void Align(Matrix &m, Vec direction, f32 weight)
{
    Vec y = Normalize(m.row[1]);
    Vec mixed = __builtin_mips5900_vadd(15, Scale(y, 1.0f - weight), Scale(direction, weight), y);
    Vec up = Normalize(mixed);
    f32 sx = __builtin_sqrtf(Dot(m.row[0], m.row[0]));
    f32 sy = __builtin_sqrtf(Dot(m.row[1], m.row[1]));
    f32 sz = __builtin_sqrtf(Dot(m.row[2], m.row[2]));
    m.row[1] = up;
    Vec x = Normalize(Cross(up, m.row[2]));
    Vec z = Cross(x, up);
    m.row[0] = Scale(x, sx);
    m.row[1] = Scale(up, sy);
    m.row[2] = Scale(z, sz);
}

static inline void Turn(Matrix &rotation, Vec v)
{
    Vec x = __builtin_mips5900_vsub(14, unit, unit, x);
    x = __builtin_mips5900_vaddbc(1, unit, unit, 8, x);
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(x, v), v, x);
    f32 root = __builtin_sqrtf((Dot(x, v) + 1.0f) * 2.0f);
    func_00359E74(&rotation, func_0044C3C8(Scale(axis, 1.0f / root), root * 0.5f));
}

static inline void SetAxes(Matrix &m, Vec down, Vec const &side)
{
    m.row[0] = Cross(down, (Vec)side);
    m.row[1] = down;
    m.q[2] = *(const u128 *)&side;
}

namespace {
/* matching device: the two update paths reuse the same matrix slots. */
struct Frame {
    Matrix base, top;
    Name name;
    Matrix combined;
    u128 offsets[4];
    Name names[4];
    Vec axes[4];
    Matrix inverse, world, rotation, temp;
};
}

/* The joint names and the four output points suggest a box with hinged sides. */
extern "C" void func_002E4518(Owner *self, void *model, Vec direction, Vec *points, f32 weight)
{
    Frame f;
    func_00441F40(&f.base);
    Skeleton *skeleton = self->skeleton;
    func_00441F40(&f.top);
    Matrix *world = func_002764E4(model);
    Matrix *local = func_002764AC(model);
    Matrix *bones = func_0023CDB4(skeleton);
    f.base = *func_00275FF8(model);
    s32 align = 0;
    if (Dot(UnitY(), direction) > 0.5f && weight > 0.0f)
        align = 1;
    if ((u8)align)
        Align(f.base, direction, weight);
    func_00267F8C(self, &f.base);

    for (s32 i = 0; i < skeleton->count; ++i) {
        s32 index = func_00276380(model, func_0023C180(skeleton, i), 0);
        if (index >= 0)
            bones[i] = local[index];
    }
    f.name = D_006FFBB0;
    f.top = world[func_00276380(model, &f.name, 0)];
    f.name = D_006FFBD0;
    bones[func_0023C194(skeleton, &f.name, 0)] = f.top;
    Multiply(f.combined, f.base, f.top);

    f.offsets[0] = (u128)Pack(2.0f, 0, 0, 1);
    f.offsets[1] = (u128)Pack(0.8f, 0, 0, 1);
    f.offsets[2] = (u128)Pack(1, 0, 0, 1);
    f.offsets[3] = (u128)Pack(1, 0, 0, 1);
    f.names[0] = D_006FFBF0;
    f.names[1] = D_006FFC10;
    f.names[2] = D_006FFC30;
    f.names[3] = D_006FFC50;
    Vec down = Scale(UnitY(), -1.0f);
    f.axes[0] = (Vec)Pack(1, 0, 0, 0);
    f.axes[1] = (Vec)Pack(-1.0f, 0, 0, 0);
    f.axes[2] = (Vec)Pack(0, 0, 1, 0);
    f.axes[3] = (Vec)Pack(0, 0, -1, 0);
    /* matching device: index names and offsets in bytes to keep the loop counter separate. */
    if (Dot(points[0], points[0]) == 0.0f) {
        for (s32 i = 0; i < 4; ++i) {
            s32 index = func_0023C194(skeleton, (Name *)((u32)f.names + (u32)(i * 32)), 0);
            func_00441F40(&f.inverse);
            u32 at = index * 64;
            Vec x = f.axes[i];
            x = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(down, x), x, down);
            /* matching device: compute the joint address after the cross product. */
            asm("" : "+r"(at) : "j"(x));
            x = __builtin_mips5900_vmulbc(8, unit, unit, 1, x);
            Matrix &joint = *(Matrix *)((u8 *)bones + at);
            joint.row[0] = x;
            joint.row[1] = down;
            joint.q[2] = *(u128 *)((u8 *)f.axes + i * 16);
            Multiply(f.world, f.combined, joint);
            f.inverse.row[0] = f.world.row[0];
            f.inverse.row[1] = f.world.row[1];
            f.inverse.row[2] = f.world.row[2];
            f.inverse.row[3] = f.world.row[3];
            points[i] = Transform(f.inverse, (Vec)*(u128 *)((u8 *)f.offsets + i * 16));
        }
    } else {
        for (s32 i = 0; i < 4; ++i) {
            s32 index = func_0023C194(skeleton, (Name *)((u32)f.names + (u32)(i * 32)), 0);
            Matrix &joint = bones[index];
            func_00441F40(&f.world);
            func_00441F40(&f.inverse);
            func_00441F40(&f.rotation);
            Vec pos = joint.row[3];
            Multiply(f.temp, f.combined, joint);
            f.world = f.temp;
            func_00359F44(&f.inverse, &f.world);
            Vec p = Transform(f.world, (Vec)*(u128 *)((u8 *)f.offsets + i * 16));
            Vec delta = __builtin_mips5900_vsub(15, points[i], p, p);
            Vec target = __builtin_mips5900_vadd(15, p, Scale(delta, 0.8f), p);
            Turn(f.rotation, Normalize(ZeroZ(Transform(f.inverse, target))));
            SetAxes(joint, down, f.axes[i]);
            Multiply(f.temp, joint, f.rotation);
            joint = f.temp;
            joint.row[3] = pos;
            Multiply(f.temp, f.combined, joint);
            f.world.row[0] = f.temp.row[0];
            f.world.row[1] = f.temp.row[1];
            f.world.row[2] = f.temp.row[2];
            f.world.row[3] = f.temp.row[3];
            points[i] = Transform(f.world, (Vec)*(u128 *)((u8 *)f.offsets + i * 16));
        }
    }
    func_0023CF80(skeleton);
}
