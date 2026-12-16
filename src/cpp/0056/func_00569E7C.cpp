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
    struct Link *link;
    f32 angle;
    u128 q;
    u8 active;
};

extern const Name D_00707010;
extern const Fn D_00707000, D_00706FF8;
extern char D_006B11E0[], D_006B11C0[];
extern f32 D_00635488;

extern "C" {
s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
int func_003167B0(void *);
void *func_0030FF80(void *);
char *func_003112B4(void *);
void *func_00317AB8(const void *);
u8 func_00316814(void *);
void func_00316820(void *);
int func_00316808(void *);
void func_003167E0(void *, int);
void func_00311318(void *, int);
void func_003103A8(void *, int);
int func_003161B8(Holder *, int, int, int);
int func_00316174(Self *, int);
void func_0030FDCC(void *, Name, Matrix);
int func_00569E7C(Self *self, int flags);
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

int func_00569E7C(Self *self, int flags)
{
    void *owner = self->owner;
    void *source = *(void **)((u8 *)owner + 0x20);
    if (self->h.p == 0) {
        Obj *n;
        self->link = (Link *)func_0030FF80(owner);
        if (self->link) {
            struct Task {
                void *vt, *owner, *data;
                int mode;
                u8 pad[0x24];
            };
            n = (Obj *)operator new(sizeof(Task));
            n->owner = owner;
            *(void **)n = D_006B11C0;
            *(void **)((u8 *)n + 8) = func_00317AB8(func_003112B4(self->link));
            *(int *)((u8 *)n + 12) = 0;
        } else {
            n = (Obj *)operator new(sizeof(Obj));
            n->owner = owner;
            n->flag = 1;
            n->value = 0;
            *(void **)n = D_006B11E0;
        }
        delete self->h.p;
        self->h.p = n;
    }
    if (func_00316814(source)) {
        func_00316820(source);
        if (func_00316808(source) >= 3)
            func_003167E0(source, 0);
    }
    if (func_003161B8(&self->h, flags, 0, self->active)) {
        if (self->link)
            func_00311318(self->link, 0);
        if (self->active) {
            Fn f = D_00707000;
            self->fn = f;
            Fn g = f;
        } else if (!func_003167B0(source)) {
            Fn f = D_00706FF8;
            self->fn = f;
            Fn g = f;
            func_003167E0(source, 0);
            func_003103A8(owner, 0);
        }
        return func_00316174(self, flags);
    }
    void *o = self->owner;
    if (!self->link) {
        self->angle += D_00635488;
        func_0030FDCC(o, D_00707010, RotY(func_0036DA14(self->angle * 2.3f) * 0.6f));
    } else {
        self->angle = 0.0f;
    }
    return 0;
}
