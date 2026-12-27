/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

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
struct Name { s128 a, b; };
/* Names are inferred: the shot starts with a header of six vectors before the data of the pool. */
struct Shot {
    s128 unk0, unk10, position, velocity, unk40, unk50;
    u8 data[0x2A0];
};
struct Self {
    u8 pad0[0x60];
    u8 data[0x2A0];
    u8 pad300[0x464 - 0x300];
    f32 yaw, pitch;
    u8 pad46C[4];
    s128 muzzle;
    u8 pad480[0x9F0 - 0x480];
    f32 reload;
};

extern "C" {
extern const char D_00716F00[], D_00717020[], D_00717030[];
extern const Name D_00716FE0, D_00717000;
void luaParam_setNamespace(const char *);
/* matching device: the definition returns the name by value; an explicit result pointer lets the two names swap places. */
void luaParam_getNameOrGivenName(Name *, const char *, const Name &);
void playSoundIfNamed(const Name &);
void BulletEntity_CannonSettings_construct(Shot *, const void *);
void *BulletEntity_Cannon_create(Shot *);
s128 BulletEntity_Cannon_getGravity();
f32 fastSin(f32);
f32 fastCos(f32);
f32 Vector_dot(s128, s128);
s128 simd_withW(s128, f32);
void Matrix_construct(Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
void drawDebugSphere(s128, s128, f32);
}

static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}
static inline Vec Transform(const Matrix &m, Vec v)
{
    Vec acc = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.row[1], v, 2, v);
    acc = __builtin_mips5900_vmaddbc(15, acc, m.row[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, acc, m.row[3], v, 8, v);
}

/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
static inline s128 Color(f32 r, f32 g, f32 b) { return packLowFirst(r, g, b, 1.0f); }

/* The rotation that turns one direction into the other. */
static inline s128 Rotation(s128 from, s128 to)
{
    f32 dot = Vector_dot(from, to) + 1.0f;
    f32 s = __builtin_sqrtf(dot + dot);
    Vec axis = Scale(Cross((Vec)from, (Vec)to), 1.0f / s);
    return simd_withW((s128)axis, s * 0.5f);
}

static inline Vec Sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec Mul(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline f32 getY(s128 v)
{
    f32 y;
    /* matching device: move the second word to a scalar. */
    asm("sll %0,%1,0" : "=r"(y) : "r"(m2c_ee_prot3w(v)));
    return y;
}
/* The vector with its height set to zero. */
static inline s128 Flat(s128 v)
{
    s128 xy;
    /* matching device: put zero over the y lane and keep x. */
    asm("pextlw %0,%2,%1" : "=r"(xy) : "r"(v), "r"(0.0f));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}
static inline f32 Length(s128 v) { return __builtin_sqrtf(Vector_dot(v, v)); }

/* Quaternion product, the inline form of simd_multiplyQuaternions. */
static inline s128 Compose(s128 a_, s128 b_)
{
    /* matching device: hold the first operand in vf1, as simd_multiplyQuaternions pins its operands. */
    Vec a = (Vec)a_;
    Vec b = (Vec)b_;
    Vec m, r, t;
    r = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    m = __builtin_mips5900_vmul(15, a, b, m);
    r = __builtin_mips5900_vmaddbc(15,
        __builtin_mips5900_vmaddbc(15, __builtin_mips5900_vmulbc(15, b, a, 8, b), a, b, 8, a), r, unit, 8, r);
    t = __builtin_mips5900_vsubbc(15, m, m, 1, t);
    t = __builtin_mips5900_vmsubbc(15, t, unit, m, 2, t);
    r = __builtin_mips5900_vmsubbc(8, t, unit, m, 4, r);
    return (s128)r;
}
/* matching device: the scratch matrix is a default argument, which fixes its place in the frame. */
static inline Matrix RotationMatrix(s128 rotation, const Matrix &scratch = Matrix())
{
    Matrix_construct((Matrix *)&scratch);
    return *Matrix_fromQuaternion((Matrix *)&scratch, rotation);
}

/* Fires a ball at a point: the start speed is 120 units per second in the direction of the barrel, adjusted so that
 * the ball lands there. */
extern "C" void CannonEntity_fire(Self *self, s128 target)
{
    Name first, second;
    luaParam_setNamespace(D_00716F00);
    second = D_00716FE0;
    luaParam_getNameOrGivenName(&first, D_00717020, second);
    playSoundIfNamed(first);
    first = D_00717000;
    luaParam_getNameOrGivenName(&second, D_00717030, first);
    playSoundIfNamed(second);

    Shot shot;
    BulletEntity_CannonSettings_construct(&shot, self->data);
    shot.position = self->muzzle;
    s128 forward = packLowFirst(0.0f, 0.0f, 1.0f, 1.0f);
    f32 x = fastCos(self->yaw);
    f32 z = fastSin(self->yaw);
    s128 aimed = packLowFirst(x, 0.0f, z, 1.0f);
    /* matching device: an extra use of the forward vector keeps it in s1. */
    asm("" : "+r"(aimed) : "r"(forward));
    s128 turn = Rotation(forward, aimed);
    f32 y = fastSin(self->pitch);
    z = fastCos(self->pitch);
    s128 raise = Rotation(forward, packLowFirst(0.0f, y, z, 1.0f));
    Matrix aim = RotationMatrix(Compose(turn, raise));
    Vec velocity = Transform(aim, (Vec)packLowFirst(0.0f, 0.0f, 120.0f, 1.0f));
    shot.velocity = raw(velocity);

    f32 height = getY(target) - getY(shot.position);
    f32 rise = getY(raw(velocity));
    s128 level = Flat(raw(velocity));
    f32 gravity = getY(BulletEntity_Cannon_getGravity());
    f32 time = (-rise - __builtin_sqrtf(rise * rise + (gravity + gravity) * height)) / gravity;
    s128 to = Flat(target);
    s128 from = Flat(shot.position);
    f32 distance = Length(raw(Sub((Vec)from, (Vec)to)));
    f32 ratio = distance / (Length(level) * time);
    *(Vec *)&shot.velocity = Mul((Vec)shot.velocity, (Vec)packLowFirst(ratio, 1.0f, ratio, 1.0f));
    drawDebugSphere(self->muzzle, Color(0.0f, 1.0f, 0.0f), 10.0f);
    BulletEntity_Cannon_create(&shot);
    self->reload = 0.0f;
}
