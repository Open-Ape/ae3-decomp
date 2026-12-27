/* Frame update of a swinging, spinning and pushed object: builds its transform from seven rotations and
   translations, draws the model with it and keeps the resulting position. Field names are inferred. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));
/* matching device: the VU constant has xyz zero and w one. */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 Pair(f32 lo, f32 hi)
{
    u128 r;
    /* matching device: pack two float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(r) : "r"(hi), "r"(lo));
    return r;
}
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy = Pair(x,y); u128 zw = Pair(z,w);
    return Q(__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

struct Vec4 { u128 q; };
struct Matrix;
extern "C" void Matrix_construct(void *);
struct Matrix {
    Vec4 r[4];
    Matrix() { Matrix_construct(this); }
};

/* matching device: these prototypes use the vector types of this file. Some definitions elsewhere use plain words
   for the same arguments and results. */
extern "C" {
v4sf *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
Matrix *Matrix_fromQuaternion(Matrix *, u128);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(v4sf);
f32 simd_getY(v4sf);
f32 simd_getZ(v4sf);
s128 simd_withW(s128, f32);
v4sf simd_multiplyQuaternions(v4sf, v4sf);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline u128 AxisQuat(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    v4sf v = __builtin_mips5900_vmulf(15, F(axis), s, __builtin_mips5900_vpromotef(s));
    return simd_withW(Q(v), fastCos(half));
}

static inline u128 Euler(u128 a)
{
    /* matching device: retain the first quaternion across the remaining axes. */
    register u128 qx asm("s3") = AxisQuat(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(F(a)) * 0.5f);
    /* matching device: bind the packed quaternion. */
    __asm__("" : "+r"(qx));
    u128 qy = AxisQuat(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(F(a)) * 0.5f);
    u128 qz = AxisQuat(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(F(a)) * 0.5f);
    return Q(simd_multiplyQuaternions(simd_multiplyQuaternions(F(qz), F(qy)), F(qx)));
}

static inline Matrix Rotation(u128 q)
{
    Matrix tmp;
    return *Matrix_fromQuaternion(&tmp, q);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r, &a, &b);
    return r;
}


static inline f32 lane(v4si v)
{
    f32 x;
    /* matching device: extract the low word of the packed vector. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline v4si high(v4si v)
{
    return (v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)v);
}

static inline v4si interleave(v4si v, f32 y)
{
    v4si pair;
    /* matching device: insert the scalar as the second word. */
    __asm__("pextlw %0,%1,%2" : "=r"(pair) : "r"(y), "r"(v));
    return pair;
}

static inline v4si join(v4si hi, v4si lo)
{
    return (v4si)__builtin_mips5900_pcpyld((v2di)hi, (v2di)lo);
}

static inline v4si setY(v4si v, f32 y) { return join(high(v), interleave(v, y)); }
static inline f32 getZ(v4si v) { return lane((v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(u128)0)); }

static inline Matrix Identity()
{
    Matrix m;
    u128 z = 0;
    u128 r3 = (u128)__builtin_mips5900_pcpyud((v2di)z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud((v2di)r3, (v2di)z);
    u128 r0 = Q(__builtin_mips5900_prot3w((v4si)r1));
    u128 r2 = Q(__builtin_mips5900_prot3w((v4si)r0));
    m.r[3].q = r3;
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    return Matrix(m);
}

static inline Matrix Translate(u128 t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, F(t), w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(u128)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    u128 r1 = (u128)__builtin_mips5900_pcpyud(r3, z);
    u128 r0 = Q(__builtin_mips5900_prot3w((v4si)r1));
    u128 r2 = Q(__builtin_mips5900_prot3w((v4si)r0));
    m.r[3].q = Q(w);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    return Matrix(m);
}
static inline v4sf mul(v4sf a, f32 k)
{
    return __builtin_mips5900_vmulf(15,a,k,__builtin_mips5900_vpromotef(k));
}
static inline v4sf point(const Vec4 *r, v4sf v)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, F(r[0].q), v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, F(r[1].q), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(r[2].q), v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, F(r[3].q), v, 8, v);
    return o;
}
/* Model, controller and two spring states inferred from the frame update. */
struct Controller {
    virtual void unused();
    virtual void unused2();
    virtual void update();
    u8 value, next;
};
struct Obj {
    u8 pad[0x30];
    v4sf position;
    u8 gap[0xAC];
    void *model;
    void *getModel() { return model; }
    u128 origin;
    u8 gap2[0x390];
    Controller *controller;
    u8 gap3[0x1C];
    u128 axis;
    f32 angle, turn;
    u8 gap4[8];
    u128 push;
    f32 distance, speed;
    u8 gap5[8];
    f32 phase;
    u8 gap6[0x2C];
    f32 tilt, yaw;
};
extern "C" {
Obj *getPlayer();
f32 personalPhone_angleOfXZ(f32,f32);
Matrix *EntityTransform_makeMatrix(u128 *);
void EntityModel_setExtraMatrix(void *,const Matrix *,s32);
Matrix EntityModel_getMatrix(void *);
extern f32 D_006999DC, D_006999D8;
}

static inline f32 absf(f32 v)
{
    f32 r;
    /* matching device: abs.s through a helper. */
    __asm__("abs.s %0,%1" : "=f"(r) : "f"(v));
    return r;
}
static inline f32 truncEE(f32 q)
{
    /* matching device: convert in the FPU without the C cast's GPR round trip. */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return q;
}

static inline f32 wrap(f32 a)
{
    if (a < 0.0f) {
        f32 t = a - 3.1415927f;
        return (t - truncEE(t / 6.2831855f) * 6.2831855f) + 3.1415927f;
    }
    f32 t = a + 3.1415927f;
    return (t - truncEE(t / 6.2831855f) * 6.2831855f) - 3.1415927f;
}
static inline void wrapAngle(f32 *a) { *a = wrap(*a); }
static inline v4sf product(v4sf a,v4sf b)
{
    return __builtin_mips5900_vmul(15,a,b,a);
}
/* matching device: value copies that leave no code. The compiler forgets its known constants every 1000
   instructions; the copies put that point after the facing rotation, as in the original's deeper inlining. */
static inline f32 same(f32 v) { return v; }
static inline f32 same4(f32 v) { return same(same(same(same(v)))); }
static inline f32 same16(f32 v) { return same4(same4(same4(same4(v)))); }
static inline f32 same96(f32 v) { return same16(same16(same16(same16(same16(same16(v)))))); }

extern "C" void PersonalPhoneEntity_updateMovement(Obj *self)
{
    Matrix spin;
    for (s32 i = 0; i >= 0; --i) {
        f32 turn = self->turn;
        if (absf(turn) > 0.19f) {
            self->angle += turn;
            self->turn = turn - turn * 0.111111104f;
            wrapAngle(&self->angle);
        } else {
            self->angle += turn;
            if (absf(wrap(self->angle)) < 0.2f)
                self->turn = 0.0f;
        }
    }
    spin = Rotation(AxisQuat(self->axis,self->angle * 0.5f));
    Matrix wave;
    f32 t = same96(self->phase * 0.3f);
    v4sf extent = mul(F(MakeVec4(3,5,5.5f,0)),0.4f);
    f32 x = fastSin(fastCos(t * 5.0f));
    f32 y = fastSin(t * 7.0f);
    f32 z = fastCos(t * 13.0f);
    u128 offset = Q(product(extent,F(MakeVec4(x,y,z,0))));
    f32 x2 = fastSin(fastCos(t * 3.0f));
    f32 y2 = fastSin(t * 5.0f);
    f32 z2 = fastCos(t * 11.0f);
    u128 angles = Q(product(F(MakeVec4(x2,y2,z2,0)),F(MakeVec4(0.07f,0.07f,0.14f,1))));
    wave = Translate(offset) * Rotation(Euler(angles));
    Matrix facing;
    v4sf target = getPlayer()->position;
    v4si delta = (v4si)__builtin_mips5900_vsub(15,target,self->position,self->position);
    delta = setY(delta,0);
    f32 heading = 1.1780972480773926f - personalPhone_angleOfXZ(lane(delta),getZ(delta));
    facing = Rotation(Euler(MakeVec4(0,heading,0,0)));
    Matrix tilt;
    if (self->tilt == 0.0f || D_006999DC <= self->tilt)
        tilt = Identity();
    else
        tilt = Rotation(Euler(MakeVec4(0,0,D_006999D8 * fastCos(self->tilt),0)));
    Matrix push;
    f32 d = self->distance, speed = self->speed;
    for (s32 i = 1; i >= 0; --i) {
        d += speed;
        speed -= d * 0.01f;
        speed *= 0.96f;
    }
    self->distance = d;
    self->speed = speed;
    push = Translate(Q(mul(F(self->push),d)));
    Matrix yaw = Rotation(Euler(MakeVec4(0,self->yaw,0,0)));
    self->origin = MakeVec4(0,20,0,1);
    Matrix m = *EntityTransform_makeMatrix(&self->origin) * wave * push * facing * spin * tilt * yaw;
    EntityModel_setExtraMatrix(self->getModel(),&m,0);
    Controller *c = self->controller;
    c->value = c->next;
    c->update();
    self->position = point(EntityModel_getMatrix(self->getModel()).r,vz);
}
