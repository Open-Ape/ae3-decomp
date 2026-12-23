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
s128 func_0044BD3C(f32, f32, f32, f32);
Hit func_0029023C(s128, s128, void *, s32, s32) throw();
void func_0044BEC0(Hit *);
void func_005E347C(Icicle *);
Name Octaword_fromText(const char *) throw();
void func_00165578(Handle *, const Name *, s128);
s32 func_001651E4(Handle *);
Effect *func_001652A8(Handle *);
s32 func_0036252C(const Name *, s128, s32, s32, u8, s32, u8, f32);
void EntityState_construct_base(State *, const Name &);
void Timer_set(f32 *, f32);
void func_003781D0(State *, State *);
}

inline Hit::~Hit() { func_0044BEC0(this); }

static inline bool nearGround(Icicle *icicle)
{
    s128 start = icicle->position;
    Vec down = (Vec)func_0044BD3C(0.0f, -10.0f, 0.0f, 1.0f);
    Vec end = __builtin_mips5900_vadd(15, (Vec)start, down, down);
    Hit hit = func_0029023C(icicle->position, (s128)end, 0, 0, 0);
    if (hit.hit)
        return true;
    return false;
}

extern "C" void DropState_onUpdate(State *self)
{
    if (!nearGround(self->owner))
        return;
    self->owner->collision.vt->set(&self->owner->collision, 1);
    func_005E347C(self->owner);
    {
        Icicle *icicle = self->owner;
        Name name = Octaword_fromText(D_00718FD0);
        Handle handle;
        func_00165578(&handle, &name, icicle->position);
        if (func_001651E4(&handle))
            func_001652A8(&handle)->scale = func_0044BD3C(5.0f, 5.0f, 5.0f, 1.0f);
    }
    func_0036252C(&self->owner->sound, self->owner->place, 64, 64, 0, 0, 0, 1.0f);
    State *next = new State;
    EntityState_construct_base(next, Octaword_fromText(D_00718FE8));
    next->vptr = BrokenState_vtable;
    Timer_set(&next->clock, 0.0f);
    func_003781D0(self, next);
    self->owner->body->active = false;
}
