/* matching device: -mvu0-use-vf1-vf31 enables the unit vector in vf0. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: read the constant unit vector from vf0. */
register Vec unit asm("vf0");

struct Name { u128 lo, hi; };

/* Field roles are inferred from the initial values. VBeginShaking_onUpdate allocates 0x90 bytes for this object. */
struct Action {
    const char *vt;
    u8 pad4[0x3C];
    s128 value;
    bool active;
    Vec first, second;
    s32 count;
    f32 timer;
};

extern "C" {
extern const char Dropable_VFalling_vtable[], D_007180F0[];
extern Name D_007180D0;
void Octaword_fromText(Name *, const char *);
void EntityState_construct_base(Action *, Name *);
/* matching device: the second argument is the address of the name here; the definition declares it as a plain word. */
void vibration_play(s32, const Name *, f32, f32);
void cameras_shake(f32, f32, f32, f32);
}

/* Constructor: names the state, sets the initial values, then starts two effects. */
extern "C" void Dropable_VFalling_construct(Action *self)
{
    Name key;
    Octaword_fromText(&key, D_007180F0);
    EntityState_construct_base(self, &key);
    self->value = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    self->first = self->second = unit;
    self->timer = 0.0f;
    u128 lo = D_007180D0.lo;
    u128 hi = D_007180D0.hi;
    self->vt = Dropable_VFalling_vtable;
    /* matching device: the stores below stay after the table store. */
    __asm__("" : "=m"(key) : : "memory");
    key.lo = lo;
    key.hi = hi;
    self->count = 0;
    self->active = false;
    vibration_play(0, &key, 5.0f, 0.3f);
    cameras_shake(0.8f, -1.5f, 0.16f, 0.0f);
}
