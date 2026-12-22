/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
// func_004FC7B4: update of a swinging part on a model joint. Places the anchor from the parent joint, turns the joint
// toward the tip, moves the tip with gravity, damping, a limit on speed and on the angle from the rest direction, and
// draws the vectors when the debug switch is on. Field names are inferred from their use.
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 is the constant vector (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 Vec(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: each inner pack takes the low words of two scalar inputs. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, (v4si)xy));
}

static inline f32 GetX(u128 v)
{
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline v4sf Add(v4sf a, v4sf b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline v4sf Mul(v4sf a, f32 b) { return __builtin_mips5900_vmulf(15, a, b, a); }

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline void Normalize(u128 &v) { v = Q(Normalized(F(v))); }

static inline f32 Dot(const u128 &a, const u128 &b)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, F(a), F(b), d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return GetX(Q(d));
}

static inline f32 Length(u128 v) { return __builtin_sqrtf(Dot(v, v)); }

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};

struct Lane { u128 *p; s32 i; u8 pad[8]; };

static inline f32 Read(const Lane &l)
{
    u128 t;
    /* matching device: select a word with the EE shift sequence. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(l.i * 4), "r"(*l.p));
    return GetX(t);
}

struct Obj;
struct Methods { u8 gap[0xC]; void (*reset)(Obj *); };
struct Model { u8 gap[0xE0]; Matrix world; };

struct Obj {
    Methods *methods;
    Model *model;
    u8 pad8[0x28];
    s32 joint, parent;
    u8 pad38[8];
    u128 rest, pivot, anchor, tip, direction, velocity, home;
    f32 restLength, damping, minCosine, stiffness, gravity, length, jitter;
    u8 unkCC, pending;
};

struct DbgDraw {
    u8 pad[0x20];
    DbgDraw();
};

extern "C" {
extern f32 D_00635488;
extern u128 D_00649110, D_00649120, D_00649230;
extern bool D_0073B9A8;
Matrix *func_0023CE90(Model *);
u128 func_0044BD80(u128, s32, f32);
u128 func_0044BD3C(f32, f32, f32, f32);
Matrix *func_00359F44(Matrix *, const Matrix *);
Matrix func_0023E46C(u128, u128, u128);
u128 func_00359D08();
void func_002478EC(DbgDraw *);
void func_00248AF4(DbgDraw *, s32);
void func_00248B10(DbgDraw *, s32);
void func_00247D84(DbgDraw *, u128, u128, f32);
void func_00247A9C(DbgDraw *, u128, u128, u128, u128);
void func_00247F38(DbgDraw *, const Matrix *);
}

inline DbgDraw::DbgDraw() { func_002478EC(this); }

static inline void Set(Lane &l, u128 *v, s32 i, f32 f)
{
    l.p = v;
    l.i = i;
    *v = func_0044BD80(*v, i, f);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix Inverse(const Matrix &a)
{
    Matrix m;
    return Matrix(*func_00359F44(&m, &a));
}

static inline v4sf Transform(const Matrix &m, v4sf v)
{
    v4sf t = v;
    t = __builtin_mips5900_vmulbc(15, F(m.x), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.y), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, F(m.z), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, F(m.w), v, 8, t);
}

extern "C" void func_004FC7B4(Obj *p)
{
    if (p->pending) {
        p->pending = 0;
        for (s32 i = 0; i < 10; ++i)
            p->methods->reset(p);
    }
    Matrix *joints = func_0023CE90(p->model);
    Matrix parent = joints[p->parent];
    u128 offset = Q(Mul(Normalized(F(p->rest)), p->restLength));
    Lane offsetW;
    Set(offsetW, &offset, 3, 1.0f);
    p->pivot = Q(Transform(parent, F(offset)));
    Lane pivotW;
    Set(pivotW, &p->pivot, 3, 1.0f);
    Lane directionW;
    Set(directionW, &offset, 3, 0.0f);

    Matrix world = p->model->world;
    /* Remove the scale. */
    {
        u128 ax = Vec(1.0f, 0.0f, 0.0f, 0.0f), ay = Vec(0.0f, 1.0f, 0.0f, 0.0f), az = Vec(0.0f, 0.0f, 1.0f, 0.0f);
        u128 x = Q(Transform(world, F(ax)));
        Normalize(x);
        u128 y = Q(Transform(world, F(ay)));
        Normalize(y);
        u128 z = Q(Transform(world, F(az)));
        Normalize(z);
        world.x = x;
        world.y = y;
        world.z = z;
    }
    p->home = Q(Transform(world * parent, F(offset)));
    offset = p->direction;
    Lane aimW;
    Set(aimW, &offset, 3, 0.0f);
    u128 aim = Q(Normalized(Transform(Inverse(world), F(offset))));
    /* matching device: a copy of the constant that lives until the debug draw. */
    f32 one = 1.0f;
    joints[p->joint] = func_0023E46C(p->pivot, aim, Vec(one, one, one, 0.0f));

    p->anchor = Q(Transform(world, F(p->pivot)));
    u128 old = p->tip;
    /* matching device: the lane index is set before the velocity address. */
    s32 axis = 1;
    p->direction = Q(Normalized(Sub(F(old), F(p->anchor))));
    p->tip = Q(Add(Add(F(p->anchor), Mul(F(p->direction), p->length)), Mul(F(p->velocity), D_00635488)));
    p->velocity = Q(Mul(Sub(F(p->tip), F(old)), 1.0f / D_00635488));
    u128 &speed = p->velocity;
    u128 random = func_00359D08();
    p->velocity = Q(Add(F(p->velocity), Mul(F(random), p->jitter)));
    Lane speedY, newSpeedY;
    speedY.p = &speed;
    speedY.i = axis;
    Set(newSpeedY, &speed, axis, Read(speedY) - p->gravity * D_00635488);
    p->velocity = Q(Mul(F(p->velocity), p->damping));
    if (Length(p->velocity) > 100.0f) {
        p->velocity = Q(Normalized(F(p->velocity)));
        p->direction = Q(Normalized(F(p->home)));
    }
    if (Dot(p->home, p->direction) / (Length(p->home) * Length(p->direction)) <= p->minCosine)
        p->direction = Q(Normalized(Add(Mul(F(p->direction), p->stiffness), Mul(Normalized(F(p->home)), 1.0f - p->stiffness))));

    if (D_0073B9A8) {
        /* matching device: the label gives the object its address name. */
        static DbgDraw draw asm("D_0072C6E0");
        func_00248AF4(&draw, 1);
        func_00248B10(&draw, 0);
        func_00247D84(&draw, p->anchor, D_00649110, 0.5f);
        func_00247D84(&draw, p->tip, D_00649120, 0.5f);
        func_00247A9C(&draw, p->anchor, D_00649110, Q(Add(F(p->anchor), Mul(F(p->direction), p->length))), D_00649110);
        func_00247A9C(&draw, p->anchor, D_00649230, Q(Add(F(p->anchor), Mul(F(p->home), p->length))), D_00649230);
        Matrix m = func_0023E46C(p->anchor, p->direction, func_0044BD3C(one, one, one, 0.0f));
        func_00247F38(&draw, &m);
    }
}

/* matching device: give the guard byte its address name. */
asm("D_0072C6C8 = _ZGVZ13func_004FC7B4E4draw");
