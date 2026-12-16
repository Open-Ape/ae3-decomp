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
    void *owner;
    bool flag;
    u8 pad[0x3F];
    int value;
    int pad4C;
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
    u8 active;
};

extern const Name D_00707010;
extern const Fn D_00707000, D_00707008;
extern char D_006B11E0[];
extern f32 D_00635488;

extern "C" {
s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
int func_003167B0(void *);
int func_003161B8(Holder *, int, int, int);
int func_00316174(Self *, int);
void func_0030FDCC(void *, Name, Matrix);
int func_0056993C(Self *self, int flags);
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

int func_0056993C(Self *self, int flags)
{
    void *owner = self->owner;
    void *source = *(void **)((u8 *)owner + 0x20);
    if (self->h.p == 0) {
        Obj *n = (Obj *)operator new(sizeof(Obj));
        n->owner = owner;
        n->flag = 0;
        *(void **)n = D_006B11E0;
        n->value = 0;
        delete self->h.p;
        self->h.p = n;
    }
    int ready = func_003167B0(source) == 1;
    if (func_003161B8(&self->h, flags, 0, ready || self->active)) {
        /* matching device: preserve both local copies of the next task. */
        if (self->active) {
            Fn f = D_00707000;
            self->fn = f;
            Fn g = f;
        } else if (ready) {
            Fn f = D_00707008;
            self->fn = f;
            Fn g = f;
        }
        return func_00316174(self, flags);
    }
    self->angle += D_00635488;
    void *o = self->owner;
    func_0030FDCC(o, D_00707010, RotY(func_0036DA14(self->angle * 2.3f) * 0.6f));
    return 0;
}
