/* matching device: -mvu0-use-vf1-vf31 makes the unit vector available in vf0. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Name {
    s128 a, b;
    Name(const char *text);
};
struct Matrix {
    Vec row[4];
    Matrix() {}
    Matrix(const Matrix &o)
    {
        row[0] = o.row[0];
        row[1] = o.row[1];
        row[2] = o.row[2];
        row[3] = o.row[3];
    }
};
/* Names are inferred: when the object is of the kind "snow", every segment closer than 300 units to the reference
 * position adds three flakes at random places inside its box, with a slightly tilted direction. */
struct Segment {
    s128 center, forward, up, side;
    f32 length, unk44, width, height, time, step;
    s32 index;
    u8 pad5C[4];
    Matrix axes;
};
struct Flake { s128 position, direction; };
struct Flakes { Flake *start, *finish, *end; };
struct Self {
    u8 pad[0x5C];
    Segment **start, **finish, **end;
    u8 pad68[0x48];
    Name kind;
    u8 padD0[0x3C];
    Flakes flakes;
};

extern "C" {
extern s32 D_00698E48;
void Octaword_fromText(Name *, const char *);
s128 func_0037A948();
f32 func_004748AC(s128, s128);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_00359D08();
f32 func_0036F4D4(s32 *);
s128 func_0044C3C8(s128, f32);
void func_00441F40(Matrix *);
Matrix *func_00359E74(Matrix *, s128);
void func_005DC3FC(Flakes *, const Flake &);
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }

static inline bool equal(s128 a, s128 b)
{
    s32 same;
    /* matching device: reduce the comparison to a 32-bit flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(m2c_ee_pceqw(a, b)));
    return same;
}
static inline bool isKind(Self *self, const Name &name)
{
    return equal(self->kind.a, name.a) && equal(self->kind.b, name.b);
}

static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec Mul(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}
static inline Vec sumXYZ(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}
static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"((s128)v));
    return x;
}

/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 vec4LowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Vec Transform(Vec x, Vec y, Vec z, Vec w, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, x, v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, y, v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, z, v, 4, v);
    return __builtin_mips5900_vmaddbc(15, acc, w, v, 8, v);
}
static inline Vec toWorld(Segment *segment, Vec v)
{
    Vec x = segment->axes.row[0];
    Vec z = segment->axes.row[2];
    /* matching device: hold the last row in vf4, which leaves vf2 for the second one. */
    register Vec w asm("vf4") = segment->axes.row[3];
    Vec y = segment->axes.row[1];
    return Transform(x, y, z, w, v);
}

/* The rotation that turns one direction into the other. */
static inline s128 Rotation(Vec from, Vec to)
{
    f32 s = __builtin_sqrtf((getX(sumXYZ(Mul(from, to))) + 1.0f) * 2.0f);
    Vec axis = Scale(Cross(from, to), 1.0f / s);
    return func_0044C3C8((s128)axis, s * 0.5f);
}
/* matching device: the scratch matrix is a default argument, which fixes its place in the frame. */
static inline Matrix RotationMatrix(s128 rotation, const Matrix &scratch = Matrix())
{
    func_00441F40((Matrix *)&scratch);
    return *func_00359E74((Matrix *)&scratch, rotation);
}

extern "C" void func_005DC0E8(Self *self)
{
    if (isKind(self, Name("snow"))) {
        Segment **it = self->start;
        for (;; ++it) {
            if (it == self->finish)
                break;
            Segment *segment = *it;
            s128 here = segment->center;
            /* matching device: build the difference over the call result in vf1. */
            register Vec delta asm("vf1") = (Vec)func_0037A948();
            delta = __builtin_mips5900_vsub(15, (Vec)here, delta, delta);
            if (__builtin_sqrtf(func_004748AC((s128)delta, (s128)delta)) < 300.0f) {
                for (s32 i = 0; i < 3; i++) {
                    Flake flake;
                    /* matching device: keep the generator's address in s3 for both calls. */
                    register s32 *random asm("s3") = &D_00698E48;
                    flake.position = flake.direction = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
                    s128 center = segment->center;
                    Vec size = (Vec)m2c_ee_vec4_bits(segment->width, segment->height,
                                                     segment->length * segment->unk44, 1.0f);
                    Vec place = Sub((Vec)func_00359D08(), (Vec)vec4LowFirst(0.5f, 0.5f, 0.5f, 1.0f));
                    Vec position = Add((Vec)center, toWorld(segment, Mul(size, place)));
                    flake.position = (s128)position;

                    s128 from = vec4LowFirst(0.0f, 0.0f, 1.0f, 1.0f);
                    f32 x = (func_0036F4D4(random) - 0.5f) * 0.1f;
                    f32 y = (func_0036F4D4(random) - 0.5f) * 0.1f;
                    s128 to = m2c_ee_vec4_bits(x, y, 1.0f, 1.0f);
                    Matrix tilt = RotationMatrix(Rotation((Vec)from, (Vec)to));
                    Vec direction = Transform(tilt.row[0], tilt.row[1], tilt.row[2], tilt.row[3],
                                              Sub(Sub(unit, unit), (Vec)segment->forward));
                    flake.direction = (s128)direction;

                    const Flake *added = &flake;
                    /* matching device: compute the flake's address before the list's. */
                    asm("" : "+r"(added));
                    func_005DC3FC(&self->flakes, *added);
                }
            }
        }
    }
}
