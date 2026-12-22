/* matching device: enable VU0 for the three transformed positions. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

/* matching device: vf0 holds (0, 0, 0, 1). */
register v4sf vz asm("vf0");

static inline u128 Q(v4si a) { return (u128)a; }
static inline v4sf F(u128 a) { return (v4sf)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    /* matching device: pack the low pair of float words. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the high pair of float words. */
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

/* The two inline states have a stride of 0x34. Each supplies a transform. */
struct State { u8 pad[0x34]; };
struct Model { u8 pad[0x590]; Matrix transform; };
struct Object {
    s32 field;
    State *state;
    u8 pad8[0x64];
    Model *model;
    u8 pad70[0x10];
    State left, right;
    u8 padE8[8];
    Vec4 point, pointA, pointB;
    u8 flag;
};

extern "C" {
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
v4sf *func_00441F70(Matrix *, const Matrix *, const Matrix *);
s32 func_00350970();
void func_00344644(Model *, State *, s32);
void func_0033A404(State *, const Matrix &);
Matrix *func_0033A430(State *);
void func_0033A9D8(State *);
}

static inline Matrix RotZ(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(c, s, 0.0f, 0.0f), r1 = func_0044BD3C(-s, c, 0.0f, 0.0f),
         r2 = func_0044BD3C(0.0f, 0.0f, 1.0f, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline Matrix RotX(f32 a)
{
    Matrix m;
    f32 s = func_0036DA14(a);
    f32 c = func_0036DBF4(a);
    u128 r0 = MakeVec4(1.0f, 0.0f, 0.0f, 0.0f), r1 = func_0044BD3C(0.0f, c, s, 0.0f),
         r2 = func_0044BD3C(0.0f, -s, c, 0.0f), r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    return Matrix(m);
}

static inline Vec4 Apply(const Matrix &m, const Vec4 &p)
{
    v4sf v = F(p.q);
    v4sf r0 = F(m.r[0].q);
    v4sf r1 = F(m.r[1].q);
    v4sf r2 = F(m.r[2].q);
    v4sf r3 = F(m.r[3].q);
    v4sf t = __builtin_mips5900_vmulbc(15, r0, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, r1, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, r2, v, 4, t);
    return Vec4((u128)__builtin_mips5900_vmaddbc(15, t, r3, v, 8, t));
}

/* The owner is read before the state is passed on. */
static inline void Bind(Model *model, State *state, s32 id)
{
    func_00344644(model, state, id);
}

extern "C" void func_0032651C(Object *self)
{
    Model *model = self->model;
    if (!func_00350970()) {
        if (!self->flag) {
            State *primary = self->state;
            Bind(self->model, primary, 8);
            Bind(self->model, &self->left, 7);
            Matrix rotation = RotZ(3.6302843f) * RotX(1.5707961f);
            rotation.r[3].q = MakeVec4(-0.5f, -1.9f, 1.7f, 1.0f);
            func_0033A404(&self->right, model->transform * rotation);
        } else {
            Bind(self->model, &self->right, 8);
        }
    } else {
        State *primary = self->state;
        Bind(self->model, primary, 8);
        Bind(self->model, &self->right, 7);
    }

    State *origin = self->state;
    Vec4 offset = MakeVec4(-4.5f, 0.0f, 1.0f, 1.0f);
    self->point = Apply(*func_0033A430(origin), offset);
    self->pointA = Apply(*func_0033A430(&self->left), offset);
    Vec4 other = MakeVec4(-7.0f, 0.0f, 2.2f, 1.0f);
    self->pointB = Apply(*func_0033A430(&self->right), other);
    func_0033A9D8(&self->left);
    func_0033A9D8(&self->right);
}
