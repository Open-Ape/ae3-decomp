#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

static inline u128 SetW(u128 v, f32 w)
{
    v4si tmp;
    __asm__("ppacw %0,%1,%2" : "=r"(tmp) : "r"(w), "r"(v));
    tmp = __builtin_mips5900_prot3w(tmp);
    return (u128)__builtin_mips5900_pcpyld((v2di)tmp, (v2di)v);
}

struct Vec4 {
    u128 q;
    Vec4() {}
    Vec4(u128 a) { q = a; }
};

struct Matrix {
    Vec4 r[4];
    Matrix();
    Matrix &SetTrans(u128 v)
    {
        r[3].q = v;
        return *this;
    }
};

struct Target;
struct Actor;

struct Hit {
    Target *target;
    s32 part;
};

extern "C" void EntityHitList_destruct(struct HitList *) throw();

struct HitList {
    Hit *data;
    s32 count;
    bool active;
    ~HitList() { EntityHitList_destruct(this); }
};

struct Target {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void OnHit(void *, s32, s32, u128) throw();
};

struct VehicleEntity_boat {
    u8 pad0[0x7C0];
    u8 f7C0[0x10];
    u128 f7D0;
    u8 pad7E0[0x130];
    u128 f910;
    u8 pad920[0xA0];
    bool b9C0;
    u8 pad9C1[0xF];
    Matrix m9D0;
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32) throw();
f32 fastSin(f32) throw();
f32 fastCos(f32) throw();
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *) throw();
void RigidBody_getMatrix(void *, Matrix *) throw();
void *getPlayer() throw();
void FoundObjects_constructInSphere(void *, s128, f32, void *, u8) throw();
void VehicleEntity_boat_interact(VehicleEntity_boat *self);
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

static inline void Call(Target *t, void *a, s32 p, u128 q) { t->OnHit(a, 0, p, q); }

void VehicleEntity_boat_interact(VehicleEntity_boat *self)
{
    if (self->b9C0) {
        RigidBody_getMatrix(self->f7C0, &self->m9D0);
        self->m9D0 = self->m9D0 * RotY(3.141592026f).SetTrans(SetW(MakeVec4(0.0f, 2.0f, 0.0f, 0.0f), 1.0f));
        HitList hits;
        FoundObjects_constructInSphere(&hits, (s128)self->f7D0, 20.0f, self, 1);
        for (s32 i = 0; i < hits.count; i++)
            Call(hits.data[i].target, getPlayer(), hits.data[i].part, self->f910);
    }
}
