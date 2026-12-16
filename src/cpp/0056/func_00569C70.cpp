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
extern const Fn D_00707040;
extern f32 D_00635488;

extern "C" {
s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
void func_0056A2B0(void *, void *, u128);
int func_003161B8(Holder *, int, int, int);
int func_00316174(Self *, int);
void func_0030FDCC(void *, Name, Matrix);
int func_00569C70(Self *self, int flags);
}

static inline Matrix RotY(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = func_0044BD3C(c, 0.0f, -s, 0.0f), r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = func_0044BD3C(s, 0.0f, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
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
int func_00569C70(Self *self, int flags)
{
    void *owner = self->owner;
    if (self->h.p == 0) {
        Obj *n = (Obj *)operator new(0x80);
        func_0056A2B0(n, owner, self->q);
        delete self->h.p;
        self->h.p = n;
    }
    if (func_003161B8(&self->h, flags, 0, 0)) {
        Fn f = D_00707040;
        self->fn = f;
        Fn g = f;
        return func_00316174(self, flags);
    }
    self->angle += D_00635488;
    void *o = self->owner;
    func_0030FDCC(o, D_00707010, RotY(func_0036DA14(self->angle * 2.3f) * 0.6f));
    return 0;
}
