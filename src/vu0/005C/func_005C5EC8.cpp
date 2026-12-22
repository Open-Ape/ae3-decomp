/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix rows read from vf0. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: read the VU zero and unit lanes from vf0. */
register Vec vz asm("vf0");

struct Name { s128 a, b; };

/* Compares both quadwords of a name. */
static inline s32 equal128(s128 a, s128 b)
{
    u64 lanes = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 same;
    /* matching device: turn the inverted lane mask into a flag. */
    __asm__("sltiu %0,%1,1" : "=r"(same) : "r"(lanes));
    return same;
}

/* The identity matrix is built in a local before its rows are copied to the call. */
struct Vec4 {
    union { Words v; Pair d; };
};

struct Matrix {
    Vec4 r[4];
    Matrix();
    void unit()
    {
        Pair z = (Pair)(s128)0;
        Pair r3 = __builtin_mips5900_pcpyud(z, (Pair)__builtin_mips5900_prot3w((Words)vz));
        r[3].v = (Words)r3;
        Pair r1 = __builtin_mips5900_pcpyud(r3, z);
        r[1].d = r1;
        Words r0 = __builtin_mips5900_prot3w((Words)r1);
        r[0].d = (Pair)r0;
        Words r2 = __builtin_mips5900_prot3w(r0);
        r[2].d = (Pair)r2;
    }
};

struct M44 {
    Pair r0;
    Pair r1;
    Pair r2;
    Words r3;
};

static inline M44 Unit()
{
    Matrix m;
    M44 t;

    m.unit();
    t.r0 = m.r[0].d;
    t.r1 = m.r[1].d;
    t.r2 = m.r[2].d;
    t.r3 = m.r[3].v;
    return t;
}

/* Settings copied into the bullet. Only the fields read by the constructor are named. */
struct Settings {
    u64 pad0[4];
    s128 pos, scale;
    u64 pad40[(0x2D0 - 0x40) / 8];
    Name model;
    u64 pad2F0[2];
};
struct Model {
    u8 pad[0x30];
    u8 visible;
};
struct Bullet {
    const void *vtable;
    u8 pad4[0x60 - 4];
    Settings settings;
    s128 pos;
    u8 pad370[0x3D0 - 0x370];
    s128 scale, rotation;
    s32 frames;
    f32 timer;
    u8 moved;
    u8 pad3F9[7];
    s128 last, delta;
    Model *model;

    /* first: the first half of the model name is empty. */
    bool unnamed(s64 first)
    {
        if (!first)
            return false;
        /* matching device: empty; a second use of first, so its test stays a separate flag. */
        asm("" : "+m"(settings.model.b) : "r"(first));
        return equal128(settings.model.b, 0);
    }
};

extern "C" {
extern const char D_00716900[], D_00716908[];
extern const void *const D_006B4688[];
void func_0020AE70(Bullet *, const char *, s32, const Settings *, s32);
void func_00379864(void *);
s128 func_00371F50();
void func_0037A6DC(f32 *, f32);
void *func_00281870();
void *func_0028197C(void *, const Name *);
void func_0035AB88(Name *, const char *);
Model *func_0027F8CC(void *, const Name *, const M44 &, s32);
void *func_0037A1CC(void *);
void func_00267F8C(Model *, void *);

void func_005C5EC8(Bullet *self, const Settings *settings)
{
    func_0020AE70(self, D_00716900, sizeof(Bullet), settings, 5);
    self->vtable = D_006B4688;
    self->settings = *settings;
    const Name *model = &self->settings.model;
    func_00379864(&self->pos);
    self->rotation = func_00371F50();
    self->frames = 0;
    func_0037A6DC(&self->timer, 0.0f);
    s128 name0 = self->settings.model.a;
    /* matching device: empty; ends the known value of delta before it is set. */
    asm("" : "+m"(self->delta));
    s128 still = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    s128 from = self->settings.pos;
    s128 eq = m2c_ee_pceqw(name0, 0);
    u64 half;
    /* matching device: ppach as a single instruction, which the scheduler issues alone. */
    __asm__("ppach %0,$0,%1" : "=r"(half) : "r"(eq));
    u64 lanes = ~half;
    self->moved = 0;
    self->last = still;
    self->delta = still;
    /* matching device: empty; keeps the store of delta ahead of the lane test. */
    asm("" : "+r"(lanes) : "m"(self->delta));
    s128 size = self->settings.scale;
    s64 first = lanes == 0;
    self->pos = from;
    self->scale = size;
    self->model = 0;
    if (!self->unnamed(first)) {
        void *models = func_00281870();
        Name name;
        func_0035AB88(&name, D_00716908);
        void *group = func_0028197C(models, &name);
        self->model = func_0027F8CC(group, model, Unit(), 0);
        if (self->model) {
            void *matrix = func_0037A1CC(&self->pos);
            func_00267F8C(self->model, matrix);
            self->model->visible = 0;
        }
    }
}
}
