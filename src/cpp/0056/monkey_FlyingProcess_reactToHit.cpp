#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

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
    Name(const Name &o) { a = o.a; b = o.b; }
};

struct Fn {
    void *f;
    int adj;
    Fn() {}
    Fn(const Fn &o) { f = o.f; adj = o.adj; }
    Fn &operator=(const Fn &o) { f = o.f; adj = o.adj; return *this; }
};

struct Obj {
    virtual ~Obj();
};

struct Holder {
    Obj *p;
    int result;
};

struct Self {
    int unk0;
    void *owner;
    Fn fn;
    Holder h;
    s32 unk18;
    f32 angle;
    u128 q;
};

extern const Name D_00707010;
extern const Fn monkey_FlyingProcess_Step_ShootOrFlee;
extern f32 game_pictureTime;

extern "C" {
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
void monkey_FlyingHurtProcess_construct(void *, void *, u128);
int monkeyTask_update(Holder *, int, int, int);
int monkeyProcess_update(Self *, int);
void monkeyBody_turnJoint(void *, Name, Matrix);
int monkey_FlyingProcess_reactToHit(Self *self, int flags);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = simd_Vector_make(c, 0.0f, -s, 0.0f), r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = simd_Vector_make(s, 0.0f, c, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    {
        /* matching device: stage the value before its store. */
        __typeof__(m.r[3].q) value = r3;
        __asm__("" : "+r"(value));
        m.r[3].q = value;
    }
    return Matrix(m);
}

static inline void SetFn(Self *s, Fn f) { s->fn = f; }
static inline void SetFn2(Self *s, Fn f) { Fn g = f; s->fn = g; }
/* The flying monkey is pushed by a hit; afterwards it shoots or flees. */
int monkey_FlyingProcess_reactToHit(Self *self, int flags)
{
    void *owner = self->owner;
    if (self->h.p == 0) {
        Obj *n = (Obj *)operator new(0x80);
        monkey_FlyingHurtProcess_construct(n, owner, self->q);
        delete self->h.p;
        self->h.p = n;
    }
    if (monkeyTask_update(&self->h, flags, 0, 0)) {
        Fn f = monkey_FlyingProcess_Step_ShootOrFlee;
        self->fn = f;
        Fn g = f;
        return monkeyProcess_update(self, flags);
    }
    self->angle += game_pictureTime;
    void *o = self->owner;
    monkeyBody_turnJoint(o, D_00707010, RotY(fastSin(self->angle * 2.3f) * 0.6f));
    return 0;
}
