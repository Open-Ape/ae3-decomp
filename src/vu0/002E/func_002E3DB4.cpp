#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 for the joint transforms. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: form the two pairs in integer registers before the final vector pack. */
static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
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
struct Owner { u8 pad[0xFC]; void *skeleton; };
struct Target { u8 pad[0x20]; Vec from, to, axis; };
}

extern "C" {
extern const Name D_006FFAF0, D_006FFB10, D_006FFB30, D_006FFB50, D_006FFB70, D_006FFB90;
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix *func_002764AC(void *);
Matrix *func_002764E4(void *);
Matrix *func_0023CDB4(void *);
Matrix *func_00275FF8(void *);
s32 func_00276380(void *, const Name *, s32);
s32 func_00267F8C(Owner *, const Matrix *);
const Name *func_0023C180(void *, s32);
s32 func_0023C168(void *, const Name *);
void func_0054C41C(u128 *, u128, u128);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0023CF80(void *);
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

static inline u128 Position(u128 v)
{
    Words zw;
    /* matching device: insert a homogeneous W without changing XYZ. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (u128)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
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
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    u128 x = Pack(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = func_0044BD3C(0.0f, c, s, 0.0f);
    u128 z = func_0044BD3C(0.0f, -s, c, 0.0f);
    u128 pos = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = (Vec)x;
    m.row[1] = (Vec)y;
    m.row[2] = (Vec)z;
    m.row[3] = (Vec)pos;
}

static inline void Multiply(Matrix &out, const Matrix &a, const Matrix &b)
{
    func_00441F40(&out);
    func_00441F70(&out, &a, &b);
}

/* matching device: specialize the offsets so each scale is a constant at the VU multiply. */
template<int Quarters>
static inline void Offset(Matrix &m, Vec v, bool subtract)
{
    Vec axis = Normalize(v);
    Vec offset = __builtin_mips5900_vmulf(15, axis, Quarters * 0.25f, axis);
    Vec p = m.row[3];
    if (subtract)
        p = __builtin_mips5900_vsub(15, p, offset, p);
    else
        p = __builtin_mips5900_vadd(15, p, offset, p);
    m.row[3] = p;
}

namespace {
/* matching device: keep the shared product slots and the name buffer in stack order. */
struct Frame {
    Matrix base, rotation;
    Name name;
    Matrix right, left, invSpine, spine, inverse, basis;
    Matrix product, intermediate, temp;
    u128 angles;
};
}

extern "C" void func_002E3DB4(Owner *self, void *model, Target *target, s32 flags)
{
    /* matching device: reserve the matrix pointer spill before the skeleton pointer. */
    Matrix *bones;
    Frame f;
    func_00441F40(&f.base);
    void *skeleton = self->skeleton;
    Matrix *world = func_002764E4(model);
    Matrix *local = func_002764AC(model);
    bones = func_0023CDB4(skeleton);
    Matrix *source = func_00275FF8(model);

    /* matching device: copy the axes through integer registers before normalizing them. */
    Words xRow = (Words)source->q[0];
    f.base.q[0] = (u128)xRow;
    Words yRow = (Words)source->q[1];
    f.base.q[1] = (u128)yRow;
    Words zRow = (Words)source->q[2];
    f.base.q[2] = (u128)zRow;
    f.base.row[3] = source->row[3];
    Offset<1>(f.base, (Vec)yRow, true);
    Offset<2>(f.base, (Vec)zRow, false);
    if (flags & 2) {
        Offset<1>(f.base, (Vec)xRow, false);
        Offset<4>(f.base, (Vec)yRow, true);
        Offset<2>(f.base, (Vec)zRow, true);
    }

    f.name = D_006FFAF0;
    s32 spineIndex = func_00276380(model, &f.name, 0);
    Multiply(f.rotation, f.base, world[spineIndex]);
    func_00267F8C(self, &f.rotation);

    for (s32 i = 0; i < 13; ++i) {
        s32 index = func_00276380(model, func_0023C180(skeleton, i), 0);
        if (index >= 0)
            bones[i] = local[index];
    }

    if (!(flags & 1)) {
        Vec dir = Normalize(__builtin_mips5900_vsub(15, target->to, target->from, target->to));
        func_00441F40(&f.rotation);
        func_00441F40(&f.right);
        func_00441F40(&f.left);
        func_00441F40(&f.invSpine);
        func_00441F40(&f.spine);
        func_00441F40(&f.inverse);
        func_00441F40(&f.basis);

        /* matching device: keep a second direction in s1 for the Y extraction after both lookups. */
        register Words dirCopy asm("s1") = (Words)dir;
        asm("" : "+r"(dirCopy));
        f.name = D_006FFB10;
        s32 right = func_0023C168(skeleton, &f.name);
        f.name = D_006FFB30;
        s32 left = func_0023C168(skeleton, &f.name);

        f.basis.row[2] = dir;
        Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
        Vec neg = __builtin_mips5900_vsub(15, zero, target->axis, zero);
        Vec side = Normalize(Cross(neg, dir));
        f.basis.row[0] = side;
        f.basis.row[1] = Cross(dir, side);
        f.basis.row[3] = (Vec)Position((u128)target->from);

        f32 x = Low((u128)dir);
        f32 y = Low((u128)__builtin_mips5900_prot3w(dirCopy));
        f32 z = Low((u128)__builtin_mips5900_pcpyud((Pair)dir, (Pair)(u128)0));
        f32 horizontal = __builtin_sqrtf(x * x + z * z);
        /* matching device: keep Y live while packing the second pair of angle inputs. */
        Words angleLo, angleHi;
        asm("ppacw %0,%1,%2" : "=r"(angleLo) : "r"(z), "r"(horizontal), "r"(y));
        asm("ppacw %0,%1,%2" : "=r"(angleHi) : "r"(0.0f), "r"(0.0f));
        u128 denominators = (u128)__builtin_mips5900_ppacw(angleHi, angleLo);
        func_0054C41C(&f.angles, Pack(-y, x, 0.0f, 0.0f), denominators);
        RotX(f.rotation, Low(f.angles));
        func_00359F44(&f.inverse, &f.basis);

        Matrix *spineWorld = func_002764E4(model);
        f.name = D_006FFB50;
        f.spine = spineWorld[func_00276380(model, &f.name, 0)];
        Matrix *rightWorld = func_002764E4(model);
        f.name = D_006FFB70;
        f.right = rightWorld[func_00276380(model, &f.name, 0)];
        Matrix *leftWorld = func_002764E4(model);
        f.name = D_006FFB90;
        f.left = leftWorld[func_00276380(model, &f.name, 0)];

        Multiply(f.product, f.base, f.spine);
        f.spine = f.product;
        Multiply(f.product, f.base, f.right);
        f.right = f.product;
        Multiply(f.product, f.base, f.left);
        f.left = f.product;
        func_00359F44(&f.invSpine, &f.spine);
        Multiply(f.temp, f.invSpine, f.basis);
        Multiply(f.intermediate, f.temp, f.rotation);
        Multiply(f.product, f.intermediate, f.inverse);
        f.rotation = f.product;

        /* matching device: add each shifted joint index to the base in that order. */
        Matrix *rightDst = (Matrix *)(((u32)right << 6) + (u32)bones);
        Multiply(f.temp, f.rotation, f.right);
        /* matching device: load the first row before reloading the matrix base in t2. */
        u128 first = f.temp.q[0];
        asm("" : "+r"(first) : : "t2");
        Matrix *leftDst = (Matrix *)(((u32)left << 6) + (u32)bones);
        rightDst->q[0] = first;
        rightDst->q[1] = f.temp.q[1];
        rightDst->q[2] = f.temp.q[2];
        rightDst->q[3] = f.temp.q[3];

        Multiply(f.temp, f.rotation, f.left);
        *leftDst = f.temp;
    }
    func_0023CF80(skeleton);
}
