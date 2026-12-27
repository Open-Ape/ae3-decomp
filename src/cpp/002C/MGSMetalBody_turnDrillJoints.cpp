#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack each pair of scalar components in a general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: keep the second packed pair in a separate register. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
};

struct Name { u128 a, b; };
struct Model;
struct Holder {
    u8 pad[0xFC];
    Model *model;
};
struct Obj {
    u8 pad0[0x204];
    Holder *f204;
    f32 f208;
};
struct Pair { s32 a, b; };

extern Name D_006FAE10, D_006FAE30;

extern "C" {
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);
f32 fastSin(f32);
f32 fastCos(f32);
s32 Animator_findNode(Model *, Name *);
Matrix *Animator_getLocalMtxArray(Model *);
void Animator_onLocalMtxChanged(Model *);
}

static inline void SetRotZ(Matrix *m, f32 a)
{
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f), r1 = simd_Vector_make(-s, c, 0.0f, 0.0f),
         r2 = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m->r[0].q = r0;
    m->r[1].q = r1;
    m->r[2].q = r2;
    m->r[3].q = r3;
}

static inline Pair Bones(Model *model)
{
    Pair p;

    /* matching device: prepare the receiver before copying either half of the first name. */
    Model *arg = model;
    asm("" : "+r"(arg));
    Name a;
    u128 low = D_006FAE10.a;
    u128 high = D_006FAE10.b;
    /* matching device: let the second quadword store fill the call delay slot. */
    asm("" : "+r"(low) : "r"(arg));
    a.a = low;
    asm("" : "+r"(high) : "r"(arg));
    a.b = high;
    p.a = Animator_findNode(arg, &a);
    Name b = D_006FAE30;
    p.b = Animator_findNode(model, &b);
    return Pair(p);
}

/* Rotate the two bones in opposite directions and retain their translations. */
extern "C" void MGSMetalBody_turnDrillJoints(Obj *self)
{
    Matrix m;
    Model *model = self->f204->model;
    Pair bones = Bones(model);
    /* matching device: keep self live through the two name lookups. */
    __asm__("" : "+r"(self));
    Matrix *mats = Animator_getLocalMtxArray(model);
    Matrix *dst;
    SetRotZ(&m, -self->f208);
    dst = mats + bones.a;
    m.r[3] = dst->r[3];
    *dst = m;
    SetRotZ(&m, self->f208);
    mats += bones.b;
    m.r[3] = mats->r[3];
    *mats = m;
    Animator_onLocalMtxChanged(model);
}
