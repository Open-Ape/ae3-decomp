#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: -mvu0-use-vf1-vf31 reserves vf0 for the fixed VU basis vector. */
register v4sf vz asm("vf0");

extern "C" {
struct Matrix;
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
s128 simd_Vector_make(f32, f32, f32, f32);
s128 simd_withW(s128, f32);
f32 fastSin(f32);
f32 fastCos(f32);
}

/* matching device: integer rows and a float last row fix the store order and register choice. */
struct Matrix {
    s128 x, y, z;
    v4sf w;
    Matrix() { Matrix_construct(this); }
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* Layout inferred from the field offsets used here. */
struct Name { s128 v[2]; };
struct Effect { u16 slot, serial; };
struct Body { u8 pad0[0x40]; v4sf position, direction; };
struct Actor { u8 pad0[0x14]; Body *body; };
struct Missile {
    void *table;
    Actor *actor;
    u8 pad8[0x198];
    Effect trail, jets[2];
};

extern "C" {
extern Name D_007067A0;
Matrix *EffectHandle_placement(Effect *);
void Puppet_getNodeMatrixByName(Matrix *, Body *, const Name *);
void monkey_HoverProcess_moveEffects(Missile *);
}

static inline v4sf AsFloats(s128 v) { return (v4sf)v; }
static inline s128 AsBits(v4sf v) { return (s128)v; }

static inline v4sf Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    s128 zw;
    /* matching device: pack both pairs of float lanes. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (v4sf)__builtin_mips5900_ppacw((v4si)zw, xy);
}

static inline v4sf Point(v4sf v)
{
    v4si zw;
    /* matching device: retain XYZ and set W in integer registers. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(1.0f), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (v4sf)__builtin_mips5900_pcpyld((v2di)zw, (v2di)v);
}

/* matching device: keep the local matrix and the returned copy in distinct slots. */
static inline Matrix Translate(v4sf t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    s128 r3 = (s128)__builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    s128 r1 = (s128)__builtin_mips5900_pcpyud((v2di)r3, z);
    s128 r0 = (s128)__builtin_mips5900_prot3w((v4si)r1);
    s128 r2 = (s128)__builtin_mips5900_prot3w((v4si)r0);
    m.w = w;
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return Matrix(m);
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    s128 r0 = AsBits(Pack(1.0f, 0.0f, 0.0f, 0.0f));
    s128 r1 = simd_Vector_make(0.0f, c, s, 0.0f);
    s128 r2 = simd_Vector_make(0.0f, -s, c, 0.0f);
    s128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = r0;
    m.y = r1;
    m.z = r2;
    m.w = AsFloats(r3);
    return Matrix(m);
}

/* Copies the matrix at m to its effect and resets the homogeneous coordinate. */
static inline void Place(Matrix *to, const s128 *m)
{
    to->x = m[0];
    to->y = m[1];
    to->z = m[2];
    to->w = AsFloats(simd_withW(m[3], 1.0f));
}

/* Keeps the trail and the two jets at the back of the flying monkey in each frame. */
void monkey_HoverProcess_moveEffects(Missile *self)
{
    Body *body = self->actor->body;
    v4sf back = __builtin_mips5900_vmulf(15, body->direction, 10.0f, back);
    v4sf point = __builtin_mips5900_vsub(15, body->position, back, point);
    EffectHandle_placement(&self->trail)->w = Point(point);

    /* matching device: raw storage, the callee fills the joint matrix. */
    s128 joint[4];
    Name name = D_007067A0;
    Puppet_getNodeMatrixByName((Matrix *)joint, body, &name);
    Matrix left = Translate(Pack(-5.0f, 4.5f, -1.5f, 1.0f));
    Matrix right = Translate(Pack(5.0f, 4.5f, -1.5f, 1.0f));
    Matrix turn = RotX(3.1415927f);

    Matrix *to = EffectHandle_placement(&self->jets[0]);
    {
        s128 full[4];
        Matrix side;
        Matrix_multiply(&side, (Matrix *)joint, &left);
        /* matching device: raw storage first, so the two matrices keep their stack order. */
        Matrix_construct((Matrix *)full);
        Matrix_multiply((Matrix *)full, &side, &turn);
        Place(to, full);
    }
    to = EffectHandle_placement(&self->jets[1]);
    {
        s128 full[4];
        Matrix side;
        Matrix_multiply(&side, (Matrix *)joint, &right);
        /* matching device: raw storage first, so the two matrices keep their stack order. */
        Matrix_construct((Matrix *)full);
        Matrix_multiply((Matrix *)full, &side, &turn);
        Place(to, full);
    }
}
