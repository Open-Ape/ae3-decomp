/* matching device: -mvu0-use-vf1-vf31 enables the identity matrix rows read from vf0. */
#include "game/entity/BulletEntity_006B4688.h"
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

struct Model {
    u8 pad[0x30];
    u8 visible;
};

/* first: the first half of the model name is empty. */
static inline bool unnamed(BulletEntity_006B4688 *self, s64 first)
{
    if (!first)
        return false;
    /* matching device: empty; a second use of first, so its test stays a separate flag. */
    asm("" : "+m"(self->settings.model.hi) : "r"(first));
    return equal128(self->settings.model.hi, 0);
}

extern "C" {
extern const char D_00716900[], D_00716908[];
extern const void *const BulletEntity_006B4688_vtable[];
void Entity_construct_base(BulletEntity_006B4688 *, const char *, s32, const BulletEntity_006B4688Settings *, s32);
void func_00379864(void *);
s128 func_00371F50();
void Timer_set(f32 *, f32);
void *func_00281870();
void *func_0028197C(void *, const Name *);
void Octaword_fromText(Name *, const char *);
Model *func_0027F8CC(void *, const Name *, const M44 &, s32);
void *func_0037A1CC(void *);
void func_00267F8C(Model *, void *);

void BulletEntity_006B4688_construct(BulletEntity_006B4688 *self, const BulletEntity_006B4688Settings *settings)
{
    Entity_construct_base(self, D_00716900, sizeof(BulletEntity_006B4688), settings, 5);
    *(const void *const **)self = BulletEntity_006B4688_vtable;
    self->settings = *settings;
    const Name *model = (const Name *)&self->settings.model;
    func_00379864(&self->transform);
    (s128 &)self->gravity = func_00371F50();
    self->frames = 0;
    Timer_set(&self->time, 0.0f);
    s128 name0 = self->settings.model.lo;
    /* matching device: empty; ends the known value of delta before it is set. */
    asm("" : "+m"((s128 &)self->movement));
    s128 still = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    s128 from = (s128 &)self->settings.position;
    s128 eq = m2c_ee_pceqw(name0, 0);
    u64 half;
    /* matching device: ppach as a single instruction, which the scheduler issues alone. */
    __asm__("ppach %0,$0,%1" : "=r"(half) : "r"(eq));
    u64 lanes = ~half;
    self->moved = 0;
    (s128 &)self->lastPosition = still;
    (s128 &)self->movement = still;
    /* matching device: empty; keeps the store of delta ahead of the lane test. */
    asm("" : "+r"(lanes) : "m"((s128 &)self->movement));
    s128 size = (s128 &)self->settings.velocity;
    s64 first = lanes == 0;
    (s128 &)self->transform.position = from;
    (s128 &)self->velocity = size;
    self->model = 0;
    if (!unnamed(self, first)) {
        void *models = func_00281870();
        Name name;
        Octaword_fromText(&name, D_00716908);
        void *group = func_0028197C(models, &name);
        self->model = func_0027F8CC(group, model, Unit(), 0);
        if (self->model) {
            void *matrix = func_0037A1CC(&self->transform);
            func_00267F8C((Model *)self->model, matrix);
            ((Model *)self->model)->visible = 0;
        }
    }
}
}
