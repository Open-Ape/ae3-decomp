#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Node {
    v4sf a, b;
    Node *next;
    void *target;
    u8 pad[8];
    f32 angle;
    u32 flags;
};
struct Obj {
    u8 pad0[0x5C];
    Node *f5C;
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s32 func_00267F8C(void *, Matrix *);
void func_00285EEC(u128, s32, f32, f32);
void func_00547B68(Obj *self);
}

static inline void SetRotation(Matrix &m, f32 a)
{
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    v4si r0 = (v4si)func_0044BD3C(c, 0.0f, -s, 0.0f), r1 = (v4si)func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         r2 = (v4si)func_0044BD3C(s, 0.0f, c, 0.0f), r3 = (v4si)func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = (u128)r0;
    m.r[1].q = (u128)r1;
    m.r[2].q = (u128)r2;
    m.r[3].q = (u128)r3;
}

void func_00547B68(Obj *self)
{
    Node *first = self->f5C;
    if (!first) return;
    Node *p = first;

    for (;;) {
        Matrix m;
        if (!(p->flags & 0x8000)) {
            SetRotation(m, p->angle);
            m.r[3].q = Q(__builtin_mips5900_vadd(15, p->a, p->b, p->a));
            func_00267F8C(p->target, &m);
            func_00285EEC(Q(__builtin_mips5900_vadd(15, p->a, p->b, p->a)), 0, 3.0f, 80.0f);
        }
        Node *n = p->next;
        if (!n) break;
        p = n;
    }
}
