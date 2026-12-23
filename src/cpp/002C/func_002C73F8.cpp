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
extern f32 D_00635488;
extern s128 D_006FAD80;
extern u8 D_00698E48[];
s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F548(void *, f32, f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
int func_00221644(void);
void *func_00268AA4(void *);
s32 func_002564AC(void *, const Name &, Matrix *);
void *func_002C9F7C(Name, s32, u128, u128, u128);
s32 func_0036252C(Name, u128, s32, s32, s32, s32, s32, f32);
void func_002C73F8(Self *self);
}

static inline u128 Row(const Matrix &m, int i) { return m.r[i].q; }

static inline Matrix NodeMatrix(Name name, void *model)
{
    Matrix m;
    func_002564AC(model, name, &m);
    return m;
}

void func_002C73F8(Self *self)
{
    if (self->life <= 0.0f)
        return;
    self->life -= D_00635488;
    Matrix base, mark, launch;
    ((Registry *)func_00221644())->getMatrix(D_006FAD80, &base);
    {
        Name name("mark_missile");
        void *model = func_00268AA4(self->f204);
        Matrix m;
        func_002564AC(model, name, &m);
        mark = m;
    }
    self->timer -= D_00635488;
    if (self->timer < 0.0f) {
        f32 a = func_0036F548(D_00698E48, -1.0f, 1.0f) * 0.5235987306f;
        f32 s = func_0036DA14(a);
        f32 c = func_0036DBF4(a);
        u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
             r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
        launch.r[0].q = r0;
        launch.r[1].q = r1;
        launch.r[2].q = r2;
        launch.r[3].q = r3;
        Matrix t;
        func_00441F70(&t, &mark, &launch);
        launch = t;
        func_002C9F7C(Name("metal_miss"), self->f200, Row(mark, 3), Row(launch, 2), Row(base, 3));
        func_0036252C(Name("MGS_ms_bomb01"), Row(mark, 3), 0x40, 0x40, 0, 0, 0, 1.0f);
        self->timer = 0.2f;
    }
}
