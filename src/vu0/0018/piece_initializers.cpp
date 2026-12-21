#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 allows interleaving the VU0 operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 holds the homogeneous unit vector. */
register Vec unit asm("vf0");

struct Matrix { Vec x, y, z, pos; };
struct Name { s128 lo, hi; };
/* matching device: halfword alignment gives the paired unaligned word loads and stores for both identifiers. */
struct Result { s16 index, id; } __attribute__((packed, aligned(2)));
struct Point { Vec position, delta; };

/* Layout inferred from the twelve point updates, model creation and effect lookup. */
struct PieceObject {
    const void *table;
    u8 pad04[12];
    Point points[12];
    u8 pad190[0x50];
    Name key;
    void *context;
    void *model;
    u8 pad208[8], data[0x150];
    s32 state;
    f32 size, time;
    s32 count;
    bool flag370, flag371;
    u8 pad372[2];
    s32 a, b, c;
    bool flag380;
    u8 pad381[3];
    void *owner;
    Result effect;
};

extern "C" {
extern const u8 D_006AA808[];
extern const Name D_006CFD50;
extern u8 D_00698E48[];
extern f32 D_00635488;
void func_004B4D94(Point *);
void func_004A9280(void *);
void func_00441F40(Matrix *);
Vec func_0044BD3C(f32, f32, f32, f32);
Vec func_00359D08();
f32 func_0036F548(void *, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Vec func_0044C3C8(Vec, f32);
Matrix *func_00359E74(Matrix *, Vec);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_0018503C(Point *, const Matrix *);
void func_001853CC(Point *, const Vec *);
void func_001853A4(Point *, Vec);
void *func_0027F8CC(void *, const Name *, Matrix *, s32);
void func_0016563C(Result *, Name *, const Matrix *);
}

static inline Vec normalized(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

static inline Vec uniformScale(f32 size)
{
    /* matching device: keep the repeated pair in t6 during the final pack. */
    register Words xy asm("t6");
    Words zw;
    /* matching device: build the two float pairs in integer registers. */
    asm("ppacw %0,%1,%1" : "=r"(xy) : "r"(size));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(size));
    return (Vec)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec withW(Vec v)
{
    Words zw;
    /* matching device: insert one in W while retaining the other three lanes. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

/* matching device: expose all three matrix copies to the caller. */
static inline __attribute__((always_inline)) void translate(Matrix &m, Matrix &copy, Matrix &out, u128 pos)
{
    func_00441F40(&m);
    Vec w;
    /* matching device: the XYZ and W moves write every lane before the first use. */
    w = __builtin_mips5900_vmove(7, (Vec)pos, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair z = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, z);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.pos = w;
    m.x = (Vec)r0;
    m.y = (Vec)r1;
    m.z = (Vec)r2;
    copy.x = (Vec)r0;
    copy.y = (Vec)r1;
    copy.z = (Vec)r2;
    copy.pos = w;
    out.pos = w;
    out.x = (Vec)r0;
    out.y = (Vec)r1;
    out.z = (Vec)r2;
}

static inline Vec sineScale(Vec axis, f32 sine)
{
    /* matching device: multiply into the register carrying the sine. */
    register Vec v asm("vf1") = __builtin_mips5900_vpromotef(sine);
    asm("vmulx.xyzw %0,%1,%0x" : "+j"(v) : "j"(axis));
    return v;
}

/* matching device: inline the common initializer so each entry keeps its own scale construction. */
static inline __attribute__((always_inline))
void initPiece(PieceObject *self, void *context, const u128 *pos, const Vec *velocity,
               const Name *key, const Name *resource, void *owner, f32 size, f32 time, bool packed)
{
    Matrix world, scale, basis, rotation, copy, temp;
    Result result;
    Name effect, source;

    /* matching device: spill the resource pointer before the first call. */
    const Name *volatile res = resource;
    self->table = D_006AA808;
    func_004B4D94(self->points);
    self->key = *key;
    func_004A9280(self->data);
    self->state = 0;
    self->size = size;
    self->time = time;
    self->count = 0;
    self->context = context;
    self->owner = owner;
    self->effect.index = -1;
    self->effect.id = -1;

    func_00441F40(&basis);
    Vec v = packed ? uniformScale(size) : func_0044BD3C(size, size, size, 0.0f);
    /* matching device: distribute the scale across the three masked row destinations. */
    register Vec y asm("vf1") = v;
    register Vec z asm("vf3") = v;
    register Vec x asm("vf2") = v;
    asm("" : "+j"(y), "+j"(z), "+j"(x));
    scale.z = basis.z = __builtin_mips5900_vsub(11, y, y, z);
    scale.x = basis.x = __builtin_mips5900_vsub(14, y, y, x);
    scale.y = basis.y = __builtin_mips5900_vsub(13, y, y, y);
    scale.pos = basis.pos = unit;

    Vec axis = withW(normalized(func_00359D08()));
    /* matching device: keep the half-angle factor in f21 and both angles in f20. */
    register f32 half asm("$f21") = 0.5f;
    register f32 angle asm("$f20") = func_0036F548(D_00698E48, -3.1415927f, 3.1415927f) * half;
    func_00441F40(&rotation);
    /* matching device: reuse s0 for the axis and the resulting quaternion. */
    register Vec xyz asm("s0") = sineScale(axis, func_0036DA14(angle));
    register Vec q asm("s0") = func_0044C3C8(xyz, func_0036DBF4(angle));
    func_00441F40(&temp);
    copy = *func_00359E74(&temp, q);
    rotation = copy;
    basis = rotation;
    func_00441F40(&world);
    func_00441F70(&world, &scale, &basis);
    world.pos = withW((Vec)*pos);
    func_0018503C(self->points, &world);

    /* matching device: overwrite the up vector with the cross product in vf1. */
    register Vec up asm("vf1");
    /* matching device: reserve vf1 for the masked writes to XZW and then Y. */
    asm("" : "=j"(up));
    up = __builtin_mips5900_vsub(13, unit, unit, up);
    up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
    asm("" : "+j"(up));
    register Vec side asm("vf1") = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(*velocity, up), up, *velocity);
    asm("" : "+j"(side));
    /* matching device: preserve the normalized axis on the stack through the sine call. */
    volatile Vec savedNormal = normalized(side);
    asm("" : "+m"(savedNormal) : "j"(side));
    angle = D_00635488 * -50.265484f * half;
    func_00441F40(&copy);
    f32 sine = func_0036DA14(angle);
    /* matching device: reload the axis in vf2 and keep the product live across cosine. */
    register Vec normal asm("vf2") = savedNormal;
    Vec spin = __builtin_mips5900_vmulf(15, normal, sine, normal);
    asm("" : "+r"(spin));
    q = func_0044C3C8(spin, func_0036DBF4(angle));
    func_00441F40(&basis);
    rotation = *func_00359E74(&basis, q);
    copy = rotation;
    temp = copy;
    func_001853CC(self->points, &temp.x);
    func_001853A4(self->points, __builtin_mips5900_vmulf(15, *velocity, D_00635488, *velocity));
    translate(copy, temp, world, *pos);
    self->model = func_0027F8CC(context, res, &world, 0);
    self->flag371 = false;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    self->flag380 = false;
    self->flag370 = false;
    Name *arg = &effect;
    /* matching device: finish the state reset before storing either copy of the key. */
    asm("" : "=m"(effect), "=m"(source) : "m"(*self));
    source = D_006CFD50;
    effect = source;
    func_0016563C(&result, arg, &world);
    self->effect = result;
}

extern "C" void func_00181CC8(PieceObject *self, void *context, const u128 *pos, const Vec *velocity,
                              const Name *key, const Name *resource, void *owner, f32 size, f32 time)
{
    initPiece(self, context, pos, velocity, key, resource, owner, size, time, true);
}

extern "C" void func_0018210C(PieceObject *self, void *context, const u128 *pos, const Vec *velocity,
                              const Name *key, const Name *resource, void *owner, f32 size, f32 time)
{
    initPiece(self, context, pos, velocity, key, resource, owner, size, time, false);
}
