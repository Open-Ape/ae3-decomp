#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for the joint transforms. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: form the two pairs in integer registers before the final vector pack. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

namespace {
/* The source and destination models share 64-byte joint matrices. */
struct Matrix {
    union {
        Vec row[4];
        u128 q[4];
    };
};
struct Name { u128 a, b; };

/* The target and cached angles are inferred from the reference joint query. */
struct Actor {
    u8 pad[0x260];
    u128 target;
    union { Vec angles; Words packed; };
    u128 orientation;
    u8 pad290[0x464];
    u32 flags;
};

struct Frame {
    Matrix reference, inverse, basis, temp;
    Name name, spine[2];
    Matrix world, rotation, product;
    Name upper[2];
    Matrix intermediate;
    union { Vec v; u128 q; } angles;
    u128 identity;
};
}

/* matching device: the returned matrix is built in its place; an assignment would copy it there. */
inline void *operator new(__SIZE_TYPE__, void *p) throw() { return p; }
extern "C" {
extern const Name D_006FF990, D_006FF9B0, D_006FF9D0, D_006FF9F0;
extern const Name D_006FFA10, D_006FFA30, D_006FFA50, D_006FFA70;
void Matrix_construct(Matrix *);
/* matching device: matrix pointers instead of vector pointers. */
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
/* matching device: matrix pointers instead of vector pointers. */
Matrix *Matrix_invert(Matrix *, const Matrix *);
Matrix *Puppet_getLocalMatrices(Actor *);
/* matching device: the returned word is used as a matrix pointer. */
Matrix *Puppet_getNodeMatrices(Actor *);
Matrix *Puppet_getMatrix(Actor *);
void Puppet_onLocalMatricesChanged(Actor *);
Matrix Puppet_markMatrixByName(Actor *, const Name *);
s32 Puppet_findNode(Actor *, const Name *, s32);
/* matching device: unsigned quadwords instead of s128. */
void simd_atan2(u128 *, u128, u128);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_Vector_make(f32, f32, f32, f32);
/* matching device: quaternions passed and returned as u128. */
u128 Quaternion_slerp(const u128 *, const u128 *, f32);
}

static inline f32 Low(u128 v)
{
    f32 value;
    /* matching device: extract the low word as a float. */
    asm("sll %0,%1,0" : "=r"(value) : "r"(v));
    return value;
}

static inline void RotX(Matrix &m, f32 angle)
{
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    Words hi, lo;
    /* matching device: pack the unit X axis from two scalar registers, zero pair first. */
    asm("ppacw %0,%1,%1" : "=r"(hi) : "r"(0.0f));
    asm("ppacw %0,%1,%2" : "=r"(lo) : "r"(0.0f), "r"(1.0f), "r"(hi));
    u128 row = (u128)__builtin_mips5900_ppacw(hi, lo);
    u128 x;
    /* matching device: keep the zero pair live through the final pack. */
    asm("" : "=r"(x) : "0"(row), "r"(hi));
    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 pos = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = (Vec)x;
    m.row[1] = (Vec)y;
    m.row[2] = (Vec)z;
    m.row[3] = (Vec)pos;
}

static inline void Multiply(Matrix &out, const Matrix &a, const Matrix &b)
{
    Matrix_construct(&out);
    Matrix_multiply(&out, &a, &b);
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

static inline void RotY(Matrix &m, f32 angle)
{
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = Pack(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 pos = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.q[0] = x;
    m.q[1] = y;
    m.q[2] = z;
    m.q[3] = pos;
}

static inline f32 LengthSquared(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return Low((u128)d);
}

static inline Vec Blend(Vec old, Vec next, f32 a, f32 b)
{
    /* matching device: keep the scaled contribution in vf3. */
    register Vec right asm("vf3") = Scale(next, b);
    Vec left = Scale(old, a);
    return __builtin_mips5900_vadd(15, left, right, left);
}

/* matching device: combine the two angle inputs with the same high pair. */
static inline u128 WithUpper(f32 x, f32 y, Words high)
{
    Words low;
    asm("ppacw %0,%1,%2" : "=r"(low) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(high, low);
}

/* Turns spine, neck and head, and the gun arm if needed, smoothly towards the point he aims at; called while he aims. */
extern "C" void MGSPlayerBody_turnUpperBodyToAim(Actor *self, f32 weight)
{
    Frame f;
    Matrix_construct(&f.reference);
    Matrix_construct(&f.inverse);
    Matrix_construct(&f.basis);
    Matrix *world = Puppet_getNodeMatrices(self);
    Matrix *local = Puppet_getLocalMatrices(self);

    f.name = D_006FF990;
    new (&f.temp) Matrix(Puppet_markMatrixByName(self, &f.name));
    f.reference = f.temp;
    f.name = D_006FF9B0;
    /* matching device: retain the scaled joint index across the base lookup. */
    u32 index = Puppet_findNode(self, &f.name, 0);
    u32 offset = index << 6;
    /* matching device: keep the return in v0 and put the selected matrix in s0. */
    register Matrix *base asm("v0") = Puppet_getMatrix(self);
    register Matrix *part asm("s0");
    asm("addu %0,%1,%2" : "=r"(part) : "r"(world), "r"(offset), "r"(base));
    /* matching device: hold the base until the joint address is ready. */
    asm("" : "+r"(base) : "r"(part));
    Multiply(f.temp, *part, *base);
    f.basis = f.temp;
    Vec delta = __builtin_mips5900_vsub(15, (Vec)self->target, f.reference.row[3], delta);
    Matrix_invert(&f.inverse, Puppet_getMatrix(self));
    Vec direction = Transform(f.inverse, delta);
    /* matching device: build the shared zero pair during the transform. */
    Pair pair;
    asm("ppacw %0,%1,%1" : "=r"(pair) : "r"(0.0f), "m"(f.inverse));
    Words high = (Words)pair;
    f32 x = Low((u128)direction);
    f32 z = Low((u128)__builtin_mips5900_pcpyud((Pair)direction, (Pair)(u128)0));
    f32 y = Low((u128)__builtin_mips5900_prot3w((Words)direction));
    f32 horizontal = __builtin_sqrtf(x * x + z * z);
    simd_atan2(&f.angles.q, WithUpper(-y, x, high), WithUpper(horizontal, z, high));

    Words raw = (Words)f.angles.q;
    /* matching device: retain the pitch word for packing the angle pair. */
    f32 pitch;
    asm("sll %0,%1,0" : "=r"(pitch) : "r"(raw) : "t6");
    f32 yaw = Low((u128)__builtin_mips5900_prot3w(raw));
    if (pitch * pitch + yaw * yaw < 1.096622467f) {
        f.angles.v = Blend(self->angles, (Vec)WithUpper(pitch, yaw, high), 0.7f, 0.3f);
    } else {
        f.angles.v = Blend(self->angles, (Vec)__builtin_mips5900_ppacw(high, high), 0.79999995f, 0.2f);
        Words zw;
        /* matching device: pack the identity quaternion from the zero pair. */
        asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(0.0f));
        f.identity = (u128)__builtin_mips5900_ppacw(zw, high);
        self->orientation = Quaternion_slerp(&self->orientation, &f.identity, 0.2f);
    }

    Words smoothed = (Words)f.angles.q;
    f32 filteredPitch = Low((u128)smoothed);
    yaw = Low((u128)__builtin_mips5900_prot3w(smoothed));
    if (LengthSquared((Vec)smoothed) < 0.0001f) {
        self->packed = smoothed;
        return;
    }
    for (s32 i = 0; i < 2; ++i) {
        f.spine[0] = D_006FF9D0;
        f.spine[1] = D_006FF9F0;
        /* matching device: keep the name offset in bytes through the lookup. */
        Matrix &joint = local[Puppet_findNode(self, (Name *)((u32)f.spine + (u32)(i * 32)), 0)];
        Matrix_construct(&f.temp);
        Matrix_construct(&f.world);
        Matrix_construct(&f.rotation);
        u128 pos = joint.q[3];
        Multiply(f.product, f.basis, joint);
        f.world = f.product;
        Matrix_invert(&f.temp, &f.basis);
        RotY(f.rotation, yaw * weight * 0.5f);
        Multiply(f.product, f.rotation, f.world);
        f.basis = f.product;
        Multiply(f.product, f.temp, f.basis);
        u128 x0 = f.product.q[0];
        /* matching device: stage the first row before the loop test. */
        asm("" : "+r"(x0));
        joint.q[0] = x0;
        joint.q[1] = f.product.q[1];
        joint.q[2] = f.product.q[2];
        joint.q[3] = pos;
    }

    for (s32 i = 0; i < 2; ++i) {
        f.upper[0] = D_006FFA10;
        f.upper[1] = D_006FFA30;
        /* matching device: keep the name offset in bytes through the lookup. */
        Matrix &joint = local[Puppet_findNode(self, (Name *)((u32)f.upper + (u32)(i * 32)), 0)];
        Matrix_construct(&f.product);
        Matrix_construct(&f.rotation);
        Matrix_construct(&f.world);
        u128 pos = joint.q[3];
        Multiply(f.temp, f.basis, joint);
        f.rotation = f.temp;
        Matrix_invert(&f.product, &f.basis);
        RotX(f.world, filteredPitch * weight * 0.5f);
        Multiply(f.temp, f.rotation, f.world);
        f.basis = f.temp;
        Multiply(f.temp, f.product, f.basis);
        joint = f.temp;
        joint.q[3] = pos;
    }

    Puppet_onLocalMatricesChanged(self);
    if (self->flags & 0x80) {
        f.name = D_006FFA50;
        Matrix &arm = local[Puppet_findNode(self, &f.name, 0)];
        Matrix_construct(&f.product);
        Matrix_construct(&f.rotation);
        u128 pos = arm.q[3];
        Matrix *updated = Puppet_getNodeMatrices(self);
        f.name = D_006FFA70;
        /* matching device: retain the scaled joint index across the base lookup. */
        u32 index = Puppet_findNode(self, &f.name, 0);
        u32 offset = index << 6;
        Actor *actor = self;
        asm("" : "+r"(actor) : "r"(offset));
        /* matching device: keep the return in v0 and put the selected matrix in s0. */
        register Matrix *base asm("v0") = Puppet_getMatrix(actor);
        register Matrix *part asm("s0");
        asm("addu %0,%1,%2" : "=r"(part) : "r"(updated), "r"(offset), "r"(base));
        /* matching device: hold the base until the joint address is ready. */
        asm("" : "+r"(base) : "r"(part));
        Multiply(f.world, *part, *base);
        f.basis = f.world;
        Matrix_invert(&f.product, &f.basis);
        RotX(f.rotation, filteredPitch * weight * 1.2f);
        Multiply(f.intermediate, f.product, f.basis);
        Matrix_construct(&f.temp);
        /* matching device: move the arm product into the left operand. */
        Matrix *p = &f.intermediate;
        asm("" : "+r"(p));
        Matrix_multiply(&f.temp, p, &f.rotation);
        /* matching device: keep the shared matrix address live across the rotation calls. */
        asm("" : : "r"(&f.world));
        Multiply(f.world, f.temp, arm);
        arm = f.world;
        arm.q[3] = pos;
        Puppet_onLocalMatricesChanged(self);
    }
    self->packed = (Words)f.angles.q;
}
