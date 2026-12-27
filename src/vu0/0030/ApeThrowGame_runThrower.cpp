/* matching device: enable VU0 for the rotation, translation and scale matrices. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: use VU registers and the fixed vf0 basis. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the scalar lanes without a memory round trip. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the scalar lanes without a memory round trip. */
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

struct Part {
    u8 pad0[0x40];
    u128 f40;
    u8 pad50[0x30];
    u128 f80;
    u8 pad90[0x60];
    u8 fF0;
    u8 padF1[0xF];
    f32 frame;
};

struct Step {
    virtual void first();
    virtual void finish();
};

struct Name { s128 a, b; };

/* Four pairs of pointers precede the frame values, with the same stride. */
struct Self {
    u8 pad0[0x1668];
    s32 f1668;
    u8 pad166C[0x44];
    Part *part[4][2];
    f32 last[4][2];
    u8 pad16F0[0x18];
    f32 f1708, f170C;
    u8 pad1710[0x2C];
    f32 angle;
};

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void Puppet_setMatrix(Part *, Matrix *);
extern f32 game_pictureRate;
s32 Task_getStep(Step *);
void Task_nextStep(Step *);
void Task_pushStep(Step *, s32, s32);
void Task_setStep(Step *, s32);
void Task_popStep(Step *);
void Octaword_fromText(Name *, const char *);
s32 Puppet_setMotion(Part *, const Name &, s32, s32, f32);
void Puppet_applyMotions(Part *);
f32 Puppet_getMotionLength(Part *, s32, s32);
void Puppet_setRate(Part *, s32, f32);
void ApeThrowGame_addSpin(Self *, f32, f32, f32);
}

struct Rows {
    u128 x;
    v4si y;
    u128 z;
    v4sf w;
    Rows() {}
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};
extern "C" void Matrix_construct(Rows *);

static inline Rows Translate(u128 t)
{
    Rows m;
    Matrix_construct(&m);
    v4sf w;
    w = __builtin_mips5900_vmove(7, (v4sf)t, w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    /* The axis variable is reused for the Z row, as in VehicleEntity_tank_onLeave. */
    u128 axis = (u128)vz;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)axis));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    u128 r0 = (u128)__builtin_mips5900_prot3w((v4si)r1);
    axis = (u128)__builtin_mips5900_prot3w((v4si)r0);
    m.w = w;
    m.y = (v4si)r1;
    m.x = r0;
    m.z = axis;
    return Rows(m);
}

struct M44 {
    v4sf r0, r1, r2, r3;
};

struct ScaleMatrix {
    v4sf r[4];
    ScaleMatrix() {}
    ScaleMatrix &scale(v4sf s)
    {
        v4sf z = __builtin_mips5900_vsub(11, s, s, s);
        v4sf x = __builtin_mips5900_vsub(14, s, s, s);
        s = __builtin_mips5900_vsub(13, s, s, s);
        r[1] = s;
        r[0] = x;
        r[2] = z;
        r[3] = vz;
        return *this;
    }
};

static inline M44 ScaleV(u128 v)
{
    ScaleMatrix m;
    M44 t;
    Matrix_construct((Rows *)&m);
    t.r3 = vz;
    m.scale((v4sf)v);
    t.r0 = m.r[0];
    t.r1 = m.r[1];
    t.r2 = m.r[2];
    return t;
}

static inline Matrix operator*(const Matrix &a, const M44 &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, (const Matrix *)&b);
    return r;
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, (const Matrix *)&a, &b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const Rows &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, (const Matrix *)&b);
    return r;
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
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

static inline void Begin(Self *self, const char *name)
{
    s32 i = self->f1668;
    Part *p = self->part[i][0];
    Name key;
    Octaword_fromText(&key, name);
    if (Puppet_setMotion(p, key, 0, 0, 0.0f))
        Puppet_applyMotions(p);
    self->last[i][0] = Puppet_getMotionLength(p, 0, 0);
    Puppet_setRate(self->part[self->f1668][0], 0, 1.0f);
}

/* Task that lets the thrower play his throwing motions and run out of his spin after he has let go. */
extern "C" void ApeThrowGame_runThrower(Self *self, Step *step)
{
    switch (Task_getStep(step)) {
    case 0:
        Begin(self, "ape_mng_throw0_b");
        self->part[self->f1668][0]->fF0 = 0;
        Task_nextStep(step);
        Task_pushStep(step, 3, 0);
        break;
    case 1:
        Begin(self, "ape_mng_throw1_b");
        self->part[self->f1668][0]->fF0 = 0;
        Task_nextStep(step);
        Task_pushStep(step, 3, 0);
        break;
    case 2:
        Begin(self, "ape_nrm_std_b");
        self->angle = 0.62831855f;
        self->part[self->f1668][0]->fF0 = 1;
        Task_setStep(step, 4);
        break;
    case 3:
        if (self->last[self->f1668][0] == self->part[self->f1668][0]->frame)
            Task_popStep(step);
        break;
    case 4:
        if (step)
            step->finish();
        break;
    }
    Matrix result;
    Matrix rot;
    ApeThrowGame_addSpin(self, -0.05f, 0.0f, 0.7f);
    self->angle += (6.2831855f / game_pictureRate) * self->f170C * -self->f1708;
    if (self->angle >= 3.1415927f)
        self->angle -= 6.2831855f;
    if (self->angle <= -3.1415927f)
        self->angle += 6.2831855f;
    rot = RotY(self->angle);
    result = Translate(self->part[self->f1668][0]->f40) * rot * ScaleV(self->part[self->f1668][0]->f80);
    Puppet_setMatrix(self->part[self->f1668][0], &result);
}
