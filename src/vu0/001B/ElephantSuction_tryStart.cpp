/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the two low float words before combining the pairs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the two low float words before combining the pairs. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Name {
    s128 a, b;
    /* matching device: distinguish the first argument copy from the later const copy.
       Read both halves before writing the first, then store the second after it. */
    Name(Name &o)
    {
        s128 lo = o.a;
        s128 hi = o.b;
        asm("" : "+r"(lo) : "r"(hi));
        a = lo;
        asm("sq %1,%0" : "=m"(b) : "r"(hi), "m"(a));
    }
    Name(const Name &o) { __builtin_memcpy(this, &o, sizeof(*this)); }
};

struct Pos {
    u128 q;
    Pos(const Pos &o) { q = o.q; }
};

/* Inferred from the position load, the matrix product and the two name calls. */
struct Model {
    u8 pad0[0x40];
    Pos f40;
};

struct Params {
    u8 pad0[0x64];
    f32 f64;
    f32 f68;
    u8 pad6C[4];
    f32 f70;
};

struct Actor {
    u8 pad0[0x2C];
    Params *f2C;
    u8 pad30[8];
    Model *f38;
    u8 pad3C[0x6A0];
    s32 f6DC;
    u8 pad6E0[0x60];
    Matrix f740;
};

struct Info {
    u16 f0;
    s16 f2;
    u8 pad4[4];
    f32 f8;
};

struct Self {
    u8 pad0[4];
    Actor *actor;
    u8 f8[0xC];
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    u8 f30[4];
    u8 f34[4];
};

extern f32 game_pictureTime;
extern Name D_006D5BD0;
extern const Name D_006D5BF0;
extern Name D_007353A0;
extern Name D_007353C0;

extern "C" {
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void ElephantTrunk_initialize(void *, Model *);
s32 enemyEffect_playWithMatrix(void *, Name *, Matrix *, s32);
Info *EffectHandle_playback(void *);
s32 elephant_playSound(Name, u128, f32);
s32 enemySound_playAt(void *, Name, Pos, f32);
s32 ElephantSuction_tryStart(Self *self);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 r2 = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

/* Starts the action in which the elephant sucks in air with its trunk, with its sound and wind effect. */
s32 ElephantSuction_tryStart(Self *self)
{
    ElephantTrunk_initialize(self->f8, self->actor->f38);
    Actor *a = self->actor;
    Params *p = a->f2C;
    f32 c = p->f70;
    self->f18 = c;
    f32 b = p->f68;
    self->f20 = b;
    self->f24 = (p->f64 - b) / c * game_pictureTime;
    self->f14 = 0.0f;
    self->f1C = 0.0f;
    Matrix m = a->f740 * RotX(1.570796371f);
    enemyEffect_playWithMatrix(self->f30, self->actor->f6DC == 1 ? &D_007353C0 : &D_007353A0, &m, 1);
    Info *info = EffectHandle_playback(self->f30);
    f32 w = info->f8;
    self->f28 = w;
    info->f2 = 0;
    Params *q = self->actor->f2C;
    self->f2C = (w * (q->f64 / q->f68) - w) / self->f18 * game_pictureTime;
    u128 pos = self->actor->f38->f40.q;
    elephant_playSound(D_006D5BD0, pos, 1.0f);
    const Name &n = D_006D5BF0;
    enemySound_playAt(self->f34, n, self->actor->f38->f40, 1.0f);
    return 1;
}
