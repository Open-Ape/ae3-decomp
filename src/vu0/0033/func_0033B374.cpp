/* One step of a swinging chain: every link is pulled towards its rest pose, pushed out of its obstacle, kept near
   its parent, and the parent is turned towards it. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 provides (0, 0, 0, 1). */
register v4sf vz asm("vf0");

/* Joint positions and matrix rows are held as 128-bit integers; the arithmetic works on four floats. */
static inline v4sf F(u128 a) { return (v4sf)a; }
static inline u128 Q(v4sf a) { return (u128)a; }

static inline v4sf Dot(v4sf a, v4sf b)
{
    v4sf d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

/* matching device: the result is written over the squared length. */
static inline v4sf Normalize(v4sf v)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1)), d);
    return d;
}

/* matching device: the same for a transformed vector, where the result replaces the vector. */
static inline v4sf NormalizeInPlace(v4sf v)
{
    v4sf d = Dot(v, v);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, q, v);
}

static inline f32 GetX(v4sf v)
{
    f32 x;
    /* matching device: read the low word without a numeric conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf Mul(v4sf a, v4sf b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline v4sf Cross(v4sf a, v4sf b) { return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a); }
static inline v4sf Scale(v4sf v, f32 value) { return __builtin_mips5900_vmulf(15, v, value, __builtin_mips5900_vpromotef(value)); }

static inline f32 Length(v4sf v) { return __builtin_sqrtf(GetX(Dot(v, v))); }

/* matching device: every step writes the 128-bit argument, so the difference is computed again by the caller. */
static inline f32 Distance(u128 a, u128 b)
{
    a = (u128)__builtin_mips5900_vsub(15, (v4sf)a, (v4sf)b, (v4sf)a);
    a = (u128)__builtin_mips5900_vmul(15, (v4sf)a, (v4sf)a, (v4sf)a);
    a = (u128)__builtin_mips5900_vaddbc(11, (v4sf)a, (v4sf)a, 2, (v4sf)a);
    return __builtin_sqrtf(GetX(__builtin_mips5900_vaddbc(15, (v4sf)a, (v4sf)a, 4, (v4sf)a)));
}

static inline v4sf Vec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack the two low words of the coordinate pair. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the last two scalar lanes before interleaving. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (v4sf)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

static inline u128 SetW(u128 v, f32 w)
{
    v4si zw;
    /* matching device: pack W alongside the original Z. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w(zw), (v2di)v);
}

/* The rows are 128-bit integers: matrix copies and vector arithmetic share the loaded rows. */
struct Matrix {
    u128 x, y, z, w;
};

static inline v4sf Transform(const Matrix &m, v4sf p)
{
    v4sf v = __builtin_mips5900_vmulbc(15, F(m.x), p, 1, p);
    v = __builtin_mips5900_vmaddbc(15, v, F(m.y), p, 2, v);
    v = __builtin_mips5900_vmaddbc(15, v, F(m.z), p, 4, v);
    return __builtin_mips5900_vmaddbc(15, v, F(m.w), p, 8, v);
}

extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_0023CE90(void *);
f32 func_0036DEC8(f32);
f32 func_0036F548(void *, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044C3C8(s128, f32);
/* matching device: the matched definition takes the quaternion as four floats. */
Matrix *func_00359E74(Matrix *, s128);
extern u8 D_00698E48[];
}

/* The stride, parent links and pair of joint matrices suggest a chain. */
struct Link {
    bool initialized;
    s16 index, parent, obstacle;
    f32 weight, low, high, angle, length, radius;
    Matrix local, world;
};
struct Model { u8 pad[0x80]; Matrix world; };
struct Owner { void *pad; Model **model; };
struct Chain;
struct Callback { void (**vt)(Callback *, Chain *, Link *); };
struct Chain {
    s32 count;
    v4sf offset, direction;
    f32 gain, stretch;
    u8 pad38[8];
    Owner **owner;
    Link *links;
    Callback *callback;
    u8 pad4C[4];
    s32 root;
    f32 scale;
    v4sf center, axis;
};

static inline void Multiply(Matrix &out, const Matrix &a, const Matrix &b)
{
    func_00441F40(&out);
    func_00441F70(&out, &a, &b);
}

static inline bool Closer(v4sf a, v4sf b, f32 limit) { return Length(Sub(a, b)) < limit; }

/* Push a point out of the sphere of an obstacle joint, along the outward direction. */
static inline void PushOut(u128 &point, u128 outward, Matrix &temp, const Matrix &world, const Matrix &joint,
    Chain *self, Link &link)
{
    Multiply(temp, world, joint);
    v4sf obstacle = F(temp.w);
#ifdef VERSION_SCPS_15096
    f32 radius = link.radius;
#else
    f32 radius = link.radius * self->scale;
#endif
    if (Closer(F(point), obstacle, radius)) {
        point = Q(Add(obstacle, Scale(Normalize(Sub(Add(F(point), Scale(F(outward), radius)), obstacle)), radius)));
        if (Closer(F(point), self->center, Length(Sub(obstacle, self->center)) + radius))
            point = Q(Add(obstacle, Scale(Normalize(Sub(F(point), obstacle)), radius)));
    }
}

/* The rotation matrix of a quaternion. */
static inline Matrix &FromQuat(Matrix &work, s128 q)
{
    func_00441F40(&work);
    return *func_00359E74(&work, q);
}

#ifdef VERSION_SCPS_15096
/* The older code draws its random numbers from the VU0 generator, inline. */
static inline f32 Random(f32 low, f32 high)
{
    v4sf r;
    f32 x;
    /* matching device: the draw changes the generator, so nothing may move across it. */
    asm volatile("vrnext.x %0,R" : "=j"(r));
    r = __builtin_mips5900_vsubbc(1, r, vz, 8, r);
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(r));
    return low + (high - low) * x;
}
#endif

extern "C" void func_0033B374(Chain *self)
{
    Matrix world, temp, current, result, rotation, buffer, copy, work;
    Model *model = *(*self->owner)->model;
    Matrix *pose = func_0023CE90(model);
    world = model->world;
    Matrix &root = pose[self->root];
    self->center = Transform(world, Add(F(root.w), self->offset));
    Multiply(temp, world, root);
    self->axis = NormalizeInPlace(Transform(temp, self->direction));

    for (s32 i = 0; i < self->count; ++i) {
        Link &link = self->links[i];
        link.local = pose[link.index];
    }

    for (s32 i = 0; i < self->count; ++i) {
        Link &link = self->links[i];
        if (!link.initialized) {
            link.initialized = true;
            link.angle = 0.0f;
            Multiply(temp, world, link.local);
            link.world = temp;
            if (link.parent >= 0) {
                temp = pose[self->links[link.parent].index];
                link.length = Length(Sub(F(temp.w), F(link.local.w)));
            }
        }
        Multiply(current, world, link.local);
        if (link.parent < 0) {
            link.world = current;
            continue;
        }
        Link &parent = self->links[link.parent];
        Matrix &joint = parent.world;
        u128 point = Q(Add(Scale(F(current.w), link.weight), Scale(F(link.world.w), 1.0f - link.weight)));
        u128 bone = Q(NormalizeInPlace(Transform(world, Sub(F(link.local.w), F(parent.local.w)))));
        u128 outward = Q(Normalize(Sub(F(parent.world.w), self->center)));
        if (link.obstacle >= 0)
            PushOut(point, outward, temp, world, pose[link.obstacle], self, link);

        f32 distance = Distance(point, joint.w);
        f32 limit = link.length * (self->stretch + 1.0f);
        if (distance > limit)
            point = Q(Add(F(joint.w), Scale(Normalize(Sub(F(point), F(joint.w))), limit)));
        limit = link.length * (1.0f - self->stretch);
        if (distance < limit)
            point = Q(Add(F(joint.w), Scale(Normalize(Sub(F(point), F(joint.w))), limit)));

        f32 low = parent.low, high = parent.high;
        v4sf step = Mul(Sub(F(point), F(link.world.w)), Vec4(0.5f, 1.0f, 0.5f, 0.0f));
        f32 length = Length(step);
        if (GetX(Dot(Normalize(step), self->axis)) < 0.1f)
            length = -length;
        parent.angle += self->gain * length;
#ifdef VERSION_SCPS_15096
        v4sf along = Normalize(Sub(F(point), F(joint.w)));
        f32 cosine = GetX(Dot(F(bone), along));
#else
        f32 cosine = GetX(Dot(F(bone), Normalize(Sub(F(point), F(joint.w)))));
#endif
        parent.angle = -func_0036DEC8(__builtin_sqrtf(1.0f - cosine * cosine) / cosine);
#ifdef VERSION_SCPS_15096
        parent.angle *= Random(low, high);
#else
        parent.angle *= func_0036F548(D_00698E48, low, high);
#endif

        v4sf axis = Normalize(Cross(F(outward), F(bone)));
        temp = joint;
        temp.w = (u128)vz;
        f32 half = parent.angle * 0.5f;
        func_00441F40(&buffer);
        v4sf xyz = Scale(axis, func_0036DA14(half));
        copy = FromQuat(work, func_0044C3C8((s128)xyz, func_0036DBF4(half)));
        buffer = copy;
        rotation = buffer;
        Multiply(result, rotation, temp);
        result.w = joint.w;
        parent.world = result;
        link.world = current;
        link.world.w = SetW(point, 1.0f);
        if (self->callback)
            self->callback->vt[0](self->callback, self, self->links);
    }
}
