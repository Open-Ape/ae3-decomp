/* matching device: -mvu0-use-vf1-vf31 enables the vector math and -fforce-addr reloads the shared constants. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef unsigned int size_t;

struct Name { s128 lo, hi; };
struct Hit {
    s128 point, normal;
    u8 pad[12];
    bool hit;
    ~Hit();
};
struct Effect {
    u8 pad[0x40];
    s128 scale;
};
struct Handle { s128 data; };
struct Switch;
struct SwitchMethods { void (*set)(Switch *, s32); };
struct Switch { SwitchMethods *vt; };
struct Body {
    u8 pad[0x30];
    bool active;
};
/* Field roles are inferred from the calls below. */
struct Icicle {
    u8 pad[0x30];
    s128 place;
    u8 pad40[0xB0];
    Name sound;
    u8 pad110[0x10];
    s128 position;
    u8 pad130[0x70];
    Body *body;
    u8 pad1A4[0x14];
    Switch collision;
};
struct State {
    void *vptr;
    u8 pad[0x10];
    Icicle *owner;
    u8 pad18[0x28];
    f32 clock;
    u8 end[0xC];
};

extern "C" {
extern const char D_00718FD0[], D_00718FE8[];
extern char BrokenState_vtable[];
s128 simd_Vector_make(f32, f32, f32, f32);
Hit LineHit_construct(s128, s128, void *, s32, s32) throw();
void SegmentHit_destruct(Hit *);
void IcicleEntity_hitPlayer(Icicle *);
Name Octaword_fromText(const char *) throw();
void effects_playAt(Handle *, const Name *, s128);
s32 EffectHandle_isAlive(Handle *);
Effect *EffectHandle_placement(Handle *);
s32 sound_playAt(const Name *, s128, s32, s32, u8, s32, u8, f32);
void EntityState_construct_base(State *, const Name &);
void Timer_set(f32 *, f32);
void EntityState_changeTo(State *, State *);
}

inline Hit::~Hit() { SegmentHit_destruct(this); }

static inline bool nearGround(Icicle *icicle)
{
    s128 start = icicle->position;
    Vec down = (Vec)simd_Vector_make(0.0f, -10.0f, 0.0f, 1.0f);
    Vec end = __builtin_mips5900_vadd(15, (Vec)start, down, down);
    Hit hit = LineHit_construct(icicle->position, (s128)end, 0, 0, 0);
    if (hit.hit)
        return true;
    return false;
}

extern "C" void DropState_onUpdate(State *self)
{
    if (!nearGround(self->owner))
        return;
    self->owner->collision.vt->set(&self->owner->collision, 1);
    IcicleEntity_hitPlayer(self->owner);
    {
        Icicle *icicle = self->owner;
        Name name = Octaword_fromText(D_00718FD0);
        Handle handle;
        effects_playAt(&handle, &name, icicle->position);
        if (EffectHandle_isAlive(&handle))
            EffectHandle_placement(&handle)->scale = simd_Vector_make(5.0f, 5.0f, 5.0f, 1.0f);
    }
    sound_playAt(&self->owner->sound, self->owner->place, 64, 64, 0, 0, 0, 1.0f);
    State *next = new State;
    EntityState_construct_base(next, Octaword_fromText(D_00718FE8));
    next->vptr = BrokenState_vtable;
    Timer_set(&next->clock, 0.0f);
    EntityState_changeTo(self, next);
    self->owner->body->active = false;
}
