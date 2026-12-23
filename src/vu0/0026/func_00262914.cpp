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
struct Matrix { u128 row[4]; };
struct Model {
    u8 pad[0x50];
    Matrix world;
    u8 pad90[0x6C];
    void *skeleton;
};
struct Actor {
    u8 pad[0x40];
    Model *model;
    u8 pad44[0x70];
    f32 height;
};

extern "C" {
extern char D_006EC540[], D_006EC430[], D_006EC440[], D_006EC550[];
int func_00266EB8(void);
int strncmp(const char *, const char *, unsigned int);
Name Octaword_fromText(const char *) throw();
s32 func_0023C168(void *, const Name &);
Matrix *func_0023CEF8(void *, s32);
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
void func_00261EF8(u128, u128, Matrix *, f32);
void func_00285E60(Matrix *, f32, f32);
}

static inline u128 position(Actor *self, const Matrix &world, const Matrix &joint)
{
    Matrix m;
    func_00441F40(&m);
    func_00441F70(&m, &world, &joint);
    return SetY(m.row[3], self->height);
}

static inline u128 add(u128 a, u128 b)
{
    v4sf v;
    return Q(__builtin_mips5900_vadd(15, F(a), F(b), v));
}

extern "C" void func_00262914(Actor *self)
{
    void *skeleton = self->model->skeleton;
    s32 a = func_0023C168(skeleton, Octaword_fromText(D_006EC540));
    s32 b = func_0023C168(skeleton, Octaword_fromText(D_006EC430));
    s32 c = func_0023C168(skeleton, Octaword_fromText(D_006EC440));
    if (a < 0)
        return;

    Matrix *joints = func_0023CEF8(skeleton, 0);
    Matrix world = self->model->world;
    u128 p = position(self, world, joints[a]);
    u128 q = position(self, world, joints[b]);
    u128 r = position(self, world, joints[c]);
    Matrix result;
    func_00441F40(&result);
    if (strncmp((const char *)func_00266EB8(), D_006EC550, 4) == 0) {
        u128 offset = MakeVec4(0.f, 0.f, -10.f, 0.f);
        func_00261EF8(q, add(q, offset), &result, 3.f);
        func_00285E60(&result, 1.f, 0.4f);
        func_00261EF8(r, add(r, offset), &result, 3.f);
        func_00285E60(&result, 1.f, 0.4f);
    } else {
        func_00261EF8(p, q, &result, 4.f);
        func_00285E60(&result, 1.f, 0.2f);
        func_00261EF8(p, r, &result, 4.f);
        func_00285E60(&result, 1.f, 0.2f);
        func_00261EF8(q, r, &result, 4.f);
        func_00285E60(&result, 1.f, 0.3f);
    }
}
