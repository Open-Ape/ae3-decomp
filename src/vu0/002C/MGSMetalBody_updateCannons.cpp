/* matching device: -mvu0-use-vf1-vf31 for launch velocity. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack pairs of floating lanes before combining the vector. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Name {
    u128 a, b;
    Name(const char *s) throw();
};

struct Self {
    u8 pad0[0x200];
    s32 f200;
    u8 pad204[0x2C];
    f32 speed;
    u8 pad234[0x24];
    f32 life;
    f32 timers[3];
};

extern "C" {
extern f32 game_pictureTime;
extern u8 gameRandom[];
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_float(void *, f32, f32);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void MGSMetalBody_aimCannons(Self *);
void *MGSGrenadeEntity_create(Name, const char *, s32, Matrix *, u128, f32);
s32 sound_playAt(Name, u128, s32, s32, s32, s32, s32, f32);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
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
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = simd_Vector_make(0.0f, c, s, 0.0f),
         r2 = simd_Vector_make(0.0f, -s, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

/* Throws grenades from the three cannons as long as their time has not run out, with a speed that depends on the
 * distance of the player. */
extern "C" void MGSMetalBody_updateCannons(Self *self)
{
    if (self->life < 0.0f)
        return;
    self->life -= game_pictureTime;
    u8 *time = (u8 *)self, *vec = (u8 *)self;
    s32 n;
    MGSMetalBody_aimCannons(self);
    for (n = 0; n < 3; n++) {
        f32 &timer = *(f32 *)(time + 0x25C);
        if (timer < 0.0f) {
            Matrix m;
            m = RotX(Random_float(gameRandom, -1.0f, 1.0f) * 3.1415927f)
                * RotY(Random_float(gameRandom, -1.0f, 1.0f) * 3.1415927f);
            m.r[3].q = *(u128 *)(vec + 0x1C0);
            f32 k = self->speed * Random_float(gameRandom, 0.8f, 1.2f) * 0.0222222209f;
            v4sf dir = (v4sf)*(u128 *)(vec + 0x190);
            u128 velocity = (u128)__builtin_mips5900_vmulf(15, dir, k, dir);
            MGSGrenadeEntity_create(Name("metal_canon"), "mgs_grenade", self->f200, &m, velocity, 3.0f);
            sound_playAt(Name("MGS_ms_granada_out"), *(u128 *)(vec + 0x1C0), 0x40, 0x40, 0, 0, 0, 1.0f);
            timer = 1.0f;
        }
        timer -= game_pictureTime;
        vec += 16;
        time += 4;
    }
}
