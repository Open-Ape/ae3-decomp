#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a) { return (u128)a; }
static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

typedef long long v2di __attribute__((vector_size(16)));

static inline u128 SetY(u128 v, f32 y)
{
    v4si t;
    __asm__("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "r"(v));
    return (u128)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((v2di)v, (v2di)v), (v2di)t);
}

struct Name { u128 a, b; };
struct Matrix { u128 row[4]; Matrix(); };
struct Model {
    u8 pad[0x50];
    Matrix world;
    u8 pad90[0x6C];
    void *skeleton;
};
struct Actor {
    u8 pad[0x40];
    Model *model;
    u8 pad44[0x62]; bool active; u8 padA7[13];
    f32 height;
};

extern "C" {
extern char D_006EC3F0[], D_006EC400[], D_006EC410[];
Name Octaword_fromText(const char *) throw();
s32 func_0023C168(void *, const Name &);
Matrix *func_0023CEF8(void *, s32);
typedef v4si v4si_44BD3C;
s128 func_0044BD3C(f32, f32, f32, f32);
s32 func_00267F8C(Model *,const Matrix &);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00261EF8(u128, u128, Matrix *, f32);
void func_00285E60(Matrix *, f32, f32);
}

static inline u128 position(Actor *self, const Matrix &world, const Matrix &joint)
{
    Matrix m;
    func_00441F70(&m, &world, &joint);
    return SetY(m.row[3], self->height);
}

static inline u128 add(u128 a, u128 b)
{
    v4sf v;
    return Q(__builtin_mips5900_vadd(15, F(a), F(b), v));
}

register v4sf vz asm("vf0");
static inline Matrix Scale(f32 s)
{
    Matrix m;
    v4sf v = (v4sf)func_0044BD3C(s, s, s, 0.0f);
    m.row[0] = Q(__builtin_mips5900_vsub(14, v, v, v));
    m.row[1] = Q(__builtin_mips5900_vsub(13, v, v, v));
    m.row[2] = Q(__builtin_mips5900_vsub(11, v, v, v));
    m.row[3] = Q(vz);
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

extern "C" void func_0026202C(Actor *self)
{
    self->active = true;
    Matrix old = self->model->world;
    func_00267F8C(self->model,old*Scale(2.5f));
    void *skeleton = self->model->skeleton;
    s32 a = func_0023C168(skeleton, Octaword_fromText(D_006EC3F0));
    s32 b = func_0023C168(skeleton, Octaword_fromText(D_006EC400));
    s32 c = func_0023C168(skeleton, Octaword_fromText(D_006EC410));
    if (a < 0)
        return;

    Matrix *joints = func_0023CEF8(skeleton, 0);
    Matrix world = self->model->world;
    u128 p = position(self, world, joints[a]);
    u128 q = position(self, world, joints[b]);
    u128 r = position(self, world, joints[c]);
    Matrix result;
    u128 offset = MakeVec4(0.f, 0.f, -20.f, 0.f);
    func_00261EF8(p, add(p, offset), &result, 5.f);
    func_00285E60(&result, 1.f, 0.3f);
    func_00261EF8(q, add(q, offset), &result, 5.f);
    func_00285E60(&result, 1.f, 0.2f);
    func_00261EF8(r, add(r, offset), &result, 5.f);
    func_00285E60(&result, 1.f, 0.2f);
}
