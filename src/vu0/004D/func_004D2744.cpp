/* Creates the boy and girl models of the stage when the cast has them, starts
 * their idle motions and clears the four stage vectors. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec unit asm("vf0");

struct Name { char text[32]; } __attribute__((aligned(16)));

struct Vector;

/* A reference to one component of a vector. */
struct Component {
    Vector *const vector;
    const s32 axis;
    Component(Vector *v, s32 i) : vector(v), axis(i) {}
    void operator=(f32 f) const;
};

struct Vector {
    s128 q;
    Component operator[](s32 i) { return Component(this, i); }
};

struct Model;
extern "C" void func_00275460(Model *, void *, s128, s128, const Name &, const Name &) throw();
struct Model {
    u8 data[0x180];
    Model(void *owner, s128 rotation, s128 axis, Name key, const Name &motion) throw()
    {
        func_00275460(this, owner, rotation, axis, key, motion);
    }
};

/* matching device: the union makes the pointer store alias the name copy, so
 * the store stays after it. */
union ModelSlot { Model *model; char bytes[4]; };

struct Stage {
    Vector vectors[4];
    ModelSlot boy, girl; /* +40, +44 */
};

extern "C" {
extern Name D_006DE660, D_006DE680, D_006DE6A0, D_006DE6C0;
extern const char D_006DE6E0[], D_006DE6F0[], D_006DE6F8[];
void *_Znwj(u32) throw();
s32 func_00253074();
s32 func_00253260(s32, const Name &);
s32 func_00276B68(Model *, const Name &, s32, s32, f32);
void func_002767F4(Model *);
f32 func_002773D4(Model *, s32, s32);
s128 func_0044BD80(s128, s32, f32);
Name Octaword_fromText(const char *) throw();
void func_004D2744(Stage *self);
}

inline void Component::operator=(f32 f) const { vector->q = func_0044BD80(vector->q, axis, f); }

static inline Name toName(const char *text) { return Octaword_fromText(text); }

/* The unit x axis. */
static inline s128 xAxis()
{
    /* matching device: v starts unset; both VU0 instructions together write every lane. */
    Vec v;
    v = __builtin_mips5900_vsub(14, unit, unit, v);
    v = __builtin_mips5900_vaddbc(1, unit, unit, 8, v);
    return (s128)v;
}

static inline s128 quaternion(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw, xy;
    /* matching device: single ppacw instructions take the float bits, x and y first. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return m2c_ee_ppacw(zw, xy);
}

static inline Model *create(const Name &key)
{
    return new Model(0, quaternion(0.0f, 0.0f, 0.0f, 1.0f), xAxis(), key, toName(D_006DE6F0));
}

static inline void start(ModelSlot &slot, Model *model, const Name &motion)
{
    Name copy = motion;
    slot.model = model;
    if (func_00276B68(model, copy, 0, 0, 1.0f))
        func_002767F4(model);
    func_002773D4(model, 0, 0);
}

static inline void set(Vector &v, f32 x, f32 y, f32 z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

void func_004D2744(Stage *self)
{
    s32 cast = func_00253074();
    s32 boy = func_00253260(cast, toName(D_006DE6E0));
    if (boy >= 0)
        start(self->boy, create(D_006DE660), D_006DE680);
    s32 girl = func_00253260(cast, toName(D_006DE6F8));
    if (girl >= 0)
        start(self->girl, create(D_006DE6A0), D_006DE6C0);
    set(self->vectors[0], 0.0f, 0.0f, 0.0f);
    set(self->vectors[1], 0.0f, 0.0f, 0.0f);
    set(self->vectors[2], 0.0f, 0.0f, 0.0f);
    set(self->vectors[3], 0.0f, 0.0f, 0.0f);
}
