#include "common.h"

// Missile launcher tick: counts down its lifetime and, when the fire timer runs out, launches a "metal_miss" from the
// "mark_missile" point turned by a random yaw of up to 30 degrees, with the "MGS_ms_bomb01" effect at the launch point.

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

struct Registry {
    virtual void f0() = 0;
    virtual void f1() = 0;
    virtual void f2() = 0;
    virtual s32 getMatrix(s128 key, Matrix *out) = 0;
};

struct Self {
    u8 pad0[0x200];
    s32 f200;
    void *f204;
    u8 pad208[0x60];
    f32 life;
    f32 timer;
};

extern "C" {
extern f32 game_pictureTime;
extern s128 D_006FAD80;
extern u8 gameRandom[];
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
f32 Random_float(void *, f32, f32);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
int getPlayer(void);
void *Model_getMarks(void *);
s32 LocatorSet_getMatrixByName(void *, const Name &, Matrix *);
void *MGSMMissileEntity_create(Name, s32, u128, u128, u128);
s32 sound_playAt(Name, u128, s32, s32, s32, s32, s32, f32);
void MGSMetalBody_updateMissiles(Self *self);
}

static inline u128 Row(const Matrix &m, int i) { return m.r[i].q; }

static inline Matrix NodeMatrix(Name name, void *model)
{
    Matrix m;
    LocatorSet_getMatrixByName(model, name, &m);
    return m;
}

/* Launches missiles at the player as long as their time has not run out, each turned by a random angle of up to 30
 * degrees. */
void MGSMetalBody_updateMissiles(Self *self)
{
    if (self->life <= 0.0f)
        return;
    self->life -= game_pictureTime;
    Matrix base, mark, launch;
    ((Registry *)getPlayer())->getMatrix(D_006FAD80, &base);
    {
        Name name("mark_missile");
        void *model = Model_getMarks(self->f204);
        Matrix m;
        LocatorSet_getMatrixByName(model, name, &m);
        mark = m;
    }
    self->timer -= game_pictureTime;
    if (self->timer < 0.0f) {
        f32 a = Random_float(gameRandom, -1.0f, 1.0f) * 0.5235987306f;
        f32 s = fastSin(a);
        f32 c = fastCos(a);
        u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
             r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
        launch.r[0].q = r0;
        launch.r[1].q = r1;
        launch.r[2].q = r2;
        launch.r[3].q = r3;
        Matrix t;
        Matrix_multiply(&t, &mark, &launch);
        launch = t;
        MGSMMissileEntity_create(Name("metal_miss"), self->f200, Row(mark, 3), Row(launch, 2), Row(base, 3));
        sound_playAt(Name("MGS_ms_bomb01"), Row(mark, 3), 0x40, 0x40, 0, 0, 0, 1.0f);
        self->timer = 0.2f;
    }
}
