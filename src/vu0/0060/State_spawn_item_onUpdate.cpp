/* matching device: -mvu0-use-vf1-vf31 enables the VU0 moves and matrix product. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the homogeneous origin. */
register Vec unit asm("vf0");

struct Body;
/* matching device: the body pointer in the union makes the name copy wait for the body load.
   Which member the game really has here is not known. */
struct Name { s128 lo; union { s128 hi; Body *link; }; };
struct Matrix { s128 x, y, z, w; };

/* Layouts inferred from the calls and field accesses. Names are guesses. */
struct Body {
    s32 (**table)(Body *, s128, Matrix *);
    u8 pad4[0x2C];
    s128 position;
    u8 pad40[0x610];
    f32 energy;
};
struct Owner {
    u8 pad0[0x14];
    Body *body;
    u8 pad18[0x34];
    f32 heat;
};
struct EntityState {
    const void *table;
    u8 pad4[0x3C];
    f32 timer;
    u8 pad44[0xC];
};
struct State_spawn_item {
    u8 pad0[0x14];
    Owner *owner;
    u8 pad18[0x2C];
    f32 timer;
    s32 count;
    bool fired;
    s32 phase;
    f32 step;
    f32 fireLimit;
    f32 endLimit;
};

extern "C" {
extern const s128 D_0071BB80;
extern const Name D_0071BB90; /* energy_full */
extern const char D_0071BBB0[]; /* cooldown */
extern const char State_cooldown_vtable[];
void Timer_advance(f32 *, f32);
f32 Timer_clamp(f32 *, f32, f32);
void Timer_set(f32 *, f32);
void Matrix_construct(Matrix *);
void *chipKind_fromText(Name *);
void chipItems_drop(s32, s128, s128, void *, s32, Body *, f32);
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(EntityState *, Name *);
void EntityState_changeTo(State_spawn_item *, EntityState *);
}

static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    return m2c_ee_vec4_bits(x, y, z, w);
}

static inline Matrix identity()
{
    Matrix m;
    Matrix_construct(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = y;
    m.z = z;
    Matrix r;
    r.x = m.x;
    r.y = m.y;
    r.z = m.z;
    r.w = m.w;
    return r;
}

static inline Vec transform(s128 x, s128 y, s128 z, s128 w, Vec v)
{
    Vec t;
    t = __builtin_mips5900_vmulbc(15, (Vec)x, v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)y, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)z, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)w, v, 8, v);
}

extern "C" void State_spawn_item_onUpdate(State_spawn_item *self)
{
    Timer_advance(&self->timer, 1.0f);
    self->count++;
    Timer_advance(&self->owner->body->energy, self->step);
    Timer_clamp(&self->owner->body->energy, 0.0f, 6.0f);
    switch (self->phase) {
    case 0:
        Timer_advance(&self->owner->heat, self->step);
        if (self->owner->heat > self->fireLimit)
            self->phase = 1;
        break;
    case 1: {
        Timer_advance(&self->owner->heat, self->step);
        Vec offset = (Vec)vec4(0.0f, 24.0f, 0.0f, 1.0f);
        Vec position = __builtin_mips5900_vadd(15, (Vec)self->owner->body->position, offset, offset);
        Matrix turn = identity();
        Vec direction = unit;
        Body *target = self->owner->body;
        if ((u8)target->table[3](target, D_0071BB80, &turn))
            direction = transform(turn.x, turn.y, turn.z, turn.w, (Vec)vec4(0.0f, 0.0f, 1.0f, 0.0f));
        Body *body = self->owner->body;
        Name name = D_0071BB90;
        chipItems_drop(1, (s128)position, (s128)direction, chipKind_fromText(&name), 1, body, 0.0f);
        self->fired = true;
        self->phase = 2;
        break;
    }
    case 2:
        Timer_advance(&self->owner->heat, self->step);
        if (self->owner->heat >= self->endLimit) {
            self->owner->heat = 0.0f;
            EntityState *next = (EntityState *)::operator new(sizeof(EntityState));
            Name name;
            Octaword_fromText(&name, D_0071BBB0);
            EntityState_construct_base(next, &name);
            next->table = State_cooldown_vtable;
            Timer_set(&next->timer, 0.0f);
            EntityState_changeTo(self, next);
        }
        break;
    }
}
