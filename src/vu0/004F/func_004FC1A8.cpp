/* matching device: enable VU0 vector builtins with -mvu0-use-vf1-vf31. */
// func_004FC1A8: constructor of a swinging part on a model joint. Looks up its settings by name, finds the joint and
// its parent, and works out the rest direction and length. func_004FC7B4 is its update. Field names are inferred.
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

static inline v4sf Sub(v4sf a, v4sf b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline v4sf Normalized(v4sf v)
{
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 Dot(const u128 &a, const u128 &b)
{
    v4sf d;
    d = __builtin_mips5900_vmul(15, F(a), F(b), d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 f;
    /* matching device: read the low word as a float without conversion. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(d));
    return f;
}

static inline f32 Length(const u128 &v) { return __builtin_sqrtf(Dot(v, v)); }

struct Matrix;
extern "C" {
void func_00441F40(Matrix *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
}

struct Matrix {
    u128 x, y, z, w;
    Matrix() { func_00441F40(this); }
};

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

struct Name {
    u128 lo, hi;
};

struct Joint {
    u8 pad[0x20];
    s32 parent;
    u8 pad24[0xC];
};

namespace Animator {
struct NodeSet {
    u8 pad[0x10];
    Joint *joints;
    Matrix *local;
    void createBasicLocalTransform();
    s32 parentOf(s32 joint) { return joints[joint].parent; }
};
}

struct Model {
    u8 pad[0xC0];
    Animator::NodeSet nodes;
};

struct Settings {
    u8 pad[0x20];
    f32 gravity, length, minCosine, jitter, damping, stiffness;
};

extern "C" {
extern u8 D_006AEB48[];
s32 func_001BEAB8();
s32 func_00246F88(const char *, s32);
void Octaword_fromText(Name *, const char *);
Settings *func_001BEA74(s32, const Name *);
s32 func_0023C194(Model *, const Name *, s32);
}

struct Obj {
    void *methods;
    Model *model;
    s32 unk8;
    u8 padC[4];
    Name name;
    s32 joint, parent;
    u8 pad38[8];
    u128 rest, pivot, anchor, tip, direction, velocity, home;
    f32 restLength, damping, minCosine, stiffness, gravity, length, jitter;
    bool aimed, pending;
};

extern "C" void func_004FC1A8(Obj *self, Model *model, const Name *name, const char *settingsName, bool aimed)
{
    self->model = model;
    self->unk8 = 0;
    self->name = *name;
    self->methods = D_006AEB48;

    s32 table = func_00246F88("animsimSpring.exdb", func_001BEAB8());
    Name key;
    Octaword_fromText(&key, settingsName);
    Settings *settings = func_001BEA74(table, &key);
    if (!settings) {
        Octaword_fromText(&key, "chief");
        settings = func_001BEA74(table, &key);
    }

    self->joint = func_0023C194(self->model, &self->name, 0);
    self->parent = self->model->nodes.parentOf(self->joint);
    if (!self->model->nodes.local)
        self->model->nodes.createBasicLocalTransform();
    Matrix *locals = self->model->nodes.local;
    self->restLength = Length(locals[self->joint].w);
    Matrix local = locals[self->joint];
    Matrix parent = locals[self->parent];

    if (aimed == true) {
        Matrix world = parent * local;
        v4sf direction = Normalized(Sub(F(world.w), F(parent.w)));
        world = parent;
        world.w = Vec(0.0f, 0.0f, 0.0f, 1.0f);
        world = Inverse(world);
        self->rest = Q(Transform(world, direction));
    } else {
        self->rest = Vec(0.0f, 0.0f, -1.0f, 0.0f);
    }
    self->aimed = aimed;
    self->pending = 1;
    self->length = settings->length;
    self->direction = self->rest;
    self->velocity = Vec(0.0f, 0.0f, 0.0f, 0.0f);
    self->damping = settings->damping;
    self->gravity = settings->gravity;
    self->minCosine = settings->minCosine;
    self->stiffness = settings->stiffness;
    self->jitter = settings->jitter;
}
