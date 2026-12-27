#include "game/entity/SaruCar2Entity.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

/* matching device: pack scalar pairs with EE ppacw */
static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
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

extern "C" {
s128 simd_Vector_make(f32, f32, f32, f32);
f32 simd_getX(v4sf);
f32 simd_getY(v4sf);
f32 simd_getZ(v4sf);
s128 simd_withW(s128, f32);
v4sf simd_multiplyQuaternions(v4sf, v4sf);
f32 fastSin(f32);
f32 fastCos(f32);
Matrix *Matrix_fromQuaternion(Matrix *, u128);
}

static inline u128 AxisAngle(u128 axis, f32 rad)
{
    f32 half = rad * 0.5f;
    f32 sn = fastSin(half);
    v4sf xyz = F(axis);
    u128 scaled = Q(__builtin_mips5900_vmulf(15, xyz, sn, xyz));
    return simd_withW(scaled, fastCos(half));
}

static inline u128 Euler(u128 angle, bool first = false)
{
    u128 axis = Q((v4si)simd_Vector_make(1.0f,0.0f,0.0f,0.0f));
    u128 x = AxisAngle(axis, simd_getX(F(angle)));
    axis = Q((v4si)simd_Vector_make(0.0f,1.0f,0.0f,0.0f));
    u128 y = AxisAngle(axis, simd_getY(F(angle)));
    axis = Q((v4si)simd_Vector_make(0.0f,0.0f,1.0f,0.0f));
    u128 z = AxisAngle(axis, simd_getZ(F(angle)));
    /* matching device: keep the first axis rotation in s6 */
    if (first) {
        register u128 held asm("s6") = x;
        asm("" : "+r"(held));
        x = held;
    }
    /* matching device: hold the second axis in s3 */
    if (first) {
        register u128 second asm("s3") = y;
        asm("" : "+r"(second));
        y = second;
    }
    return Q(simd_multiplyQuaternions(simd_multiplyQuaternions(F(z), F(y)), F(x)));
}

static inline Matrix Rotation(u128 q)
{
    Matrix tmp;
    return *Matrix_fromQuaternion(&tmp, q);
}

extern "C" {
v4sf *Matrix_multiply(Matrix *,const Matrix *, const Matrix *);
s32 Model_setMatrix(void *, void *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_multiply(&r,&a,&b);
    return r;
}

typedef long long v2di __attribute__((vector_size(16)));
/* matching device: use the VU constant vector */
register v4sf vz asm("vf0");
static inline u128 Q(v2di a) { return (u128)a; }

static inline Matrix Translate(Vec4 t)
{
    Matrix m;
    v4sf w;
    w = __builtin_mips5900_vmove(7, F(t.q), w);
    w = __builtin_mips5900_vmove(8, vz, w);
    v2di z = (v2di)(__int128_t)0;
    v2di r3 = __builtin_mips5900_pcpyud(z, (v2di)__builtin_mips5900_prot3w((v4si)vz));
    v2di r1 = __builtin_mips5900_pcpyud(r3, z);
    v4si r0 = __builtin_mips5900_prot3w((v4si)r1);
    v4si r2 = __builtin_mips5900_prot3w(r0);
    m.r[3].q = Q(w);
    m.r[0].q = Q(r0);
    m.r[1].q = Q(r1);
    m.r[2].q = Q(r2);
    return Matrix(m);
}

static inline v4sf point(const Matrix &m, v4sf v)
{
    v4sf t, o;
    t = __builtin_mips5900_vmulbc(15, F(m.r[0].q), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[1].q), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.r[2].q), v, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, F(m.r[3].q), v, 8, o);
    return o;
}
static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f), r1 = Q((v4si)simd_Vector_make(-s, c, 0.0f, 0.0f)),
         r2 = Q((v4si)simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f)), r3 = Q((v4si)simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f));
    /* matching device: preserve the rotation rows across conversion */
    register u128 row1 asm("s3") = r1;
    register u128 row2 asm("s1") = r2;
    asm("" : "+r"(row1), "+r"(row2));
    r1 = row1;
    r2 = row2;
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    /* matching device: order the final rotation row store */
    register u128 last asm("v0") = r3;
    asm("" : "+r"(last));
    r3 = last;
    m.r[3].q = r3;
    return Matrix(m);
}
static inline f32 GetX(v4si v)
{
    /* matching device: extract the low word in t6 */
    register f32 f asm("t6");
    register v4si lane asm("t6") = v;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(lane));
    return f;
}

static inline f32 reduce_period(f32 value, f32 period) {
    f32 q = value / period;
    /* matching device: use the EE floating-point conversion mode for the period count */
    __asm__("cvt.w.s %0,%0\n\tcvt.s.w %0,%0" : "+f"(q));
    return value - q * period;
}

struct Key {
    f32 pos[4], quat[4], scale[4];
};
struct Motion {
    virtual void a() = 0;
    virtual void b() = 0;
    virtual void c() = 0;
    virtual void d() = 0;
    virtual void e() = 0;
    virtual void f() = 0;
    virtual f32 duration() = 0;
    virtual void sample(Key *,s32,f32) = 0;
};
struct Fn {};
struct iterator { void **p; };
extern "C" {
Matrix *Matrix_makeTranslation(Matrix *,u128);
s32 EntityModel_setExtraMatrix(s32 *, Matrix *,s32);
void InfTransmitter_setMatrix(void *, void *);
void InfTransmitter_transmit(void *);
Fn EntityModels_preDraw(iterator,iterator,Fn);
void SaruCar2Entity_placeLamp(SaruCar2Entity *);
void SaruCar2Entity_placeSparks(SaruCar2Entity *);
void SaruCar2Entity_addCollision(SaruCar2Entity *);
void SaruCar2Entity_placeTailLamps(SaruCar2Entity *);
}
static inline Matrix Scale(u128 q)
{
    Matrix tmp;
    return *Matrix_makeTranslation(&tmp,q);
}
extern "C" void SaruCar2Entity_preDraw(SaruCar2Entity *self)
{
    Matrix base;
    Key key;
    u8 *lights = self->transmitter;
    f32 t = reduce_period(self->pathTime,(*(Motion **)self->path)->duration());
    (*(Motion **)self->path)->sample(&key,0x111,t);
    base = Rotation(Q((v4si)simd_Vector_make(key.quat[0],key.quat[1],key.quat[2],key.quat[3])));
    Matrix a = Scale(self->drawPosition) * base;
    Matrix b = Rotation(Euler(MakeVec4(0,self->yaw,0,0),true)) * RotZ(self->yaw * 0.22f);
    Matrix c = Rotation(Euler(MakeVec4(0,self->hitTurn,0,0)));
    Matrix m = a * b * c;
    EntityModel_setExtraMatrix((s32 *)self->model,&m,0);
    v4sf p = point(m,vz);
    v4sf d = __builtin_mips5900_vsub(15,p,self->lastPosition,self->lastPosition);
    self->lastPosition = p;
    self->movement = d;
    v4sf prod = __builtin_mips5900_vmul(15,d,d,d);
    prod = __builtin_mips5900_vaddbc(11,prod,prod,2,prod);
    prod = __builtin_mips5900_vaddbc(15,prod,prod,4,prod);
    self->speed = __builtin_sqrtf(GetX((v4si)prod));
    InfTransmitter_setMatrix(lights,self->transform);
    InfTransmitter_transmit(lights);
    iterator last = (iterator &)self->modelsEnd;
    iterator first = (iterator &)self->modelsBegin;
    EntityModels_preDraw(first,last,Fn());
    SaruCar2Entity_placeLamp(self);
    SaruCar2Entity_placeSparks(self);
    SaruCar2Entity_addCollision(self);
    SaruCar2Entity_placeTailLamps(self);
}
