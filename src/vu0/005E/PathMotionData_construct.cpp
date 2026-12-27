/* matching device: -mvu0-use-vf1-vf31 enables the VU constant register used by the identity matrices. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit basis. */
register Vec unit asm("vf0");

struct Name { s128 lo, hi; };
struct Matrix {
    s128 x, y, z, w;
    Matrix() {}
};
struct EntityState { const void *vt; u8 pad[0x3C]; };
struct Manager { void *owner; };

extern "C" {
extern const char D_0071A290[]; /* IdlePathBehavior */
extern const void *const IdlePathBehavior_vtable[];
void Matrix_construct(Matrix *);
void Timer_set(void *, f32);
void RequestFlag_construct(void *, s32);
void EntityStateMachineHandle_construct(Manager *, void *);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(EntityState *, const Name &);
void EntityStateMachine_change(Manager *, EntityState *);
}

struct Timer {
    f32 value;
    Timer(f32 v) { Timer_set(this, v); }
};

/* Path follower state. The names are inferred from the calls and from the initial values. */
struct Self {
    Manager *manager;
    u8 pad4[0xC];
    Matrix current, previous;
    u8 pad90[0x20];
    s32 index;
    Timer limit;
    u8 padB8[8];
    s128 origin, samples[4];
    Timer first, second;
    f32 scale;
    s32 count;
    f32 speed;
    u8 child[4];
};

/* The rows stay plain 128-bit values: vector-typed temporaries change the order of the row stores. */
static inline Matrix identity()
{
    Matrix m;
    Matrix_construct(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.y = y;
    m.x = x;
    m.z = z;
    return Matrix(m);
}

extern "C" void PathMotionData_construct(Self *self, void *owner)
{
    Name name;
    Matrix_construct(&self->current);
    Matrix_construct(&self->previous);
    Timer_set(&self->limit, 0.0f);
    Timer_set(&self->first, 0.0f);
    Timer_set(&self->second, 0.0f);
    RequestFlag_construct(self->child, 0);
    Manager *manager = new Manager;
    EntityStateMachineHandle_construct(manager, owner);
    self->manager = manager;
    EntityState *behavior = new EntityState;
    Octaword_fromText(&name, D_0071A290);
    EntityState_construct_base(behavior, name);
    behavior->vt = IdlePathBehavior_vtable;
    EntityStateMachine_change(self->manager, behavior);
    self->current = identity();
    self->previous = identity();
    self->index = -1;
    self->limit = Timer(999.0f);
    self->origin = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    self->speed = 0.0f;
    self->scale = 1.0f;
    self->samples[0] = 0;
    self->samples[1] = 0;
    self->samples[2] = 0;
    self->samples[3] = 0;
    self->count = 0;
}
