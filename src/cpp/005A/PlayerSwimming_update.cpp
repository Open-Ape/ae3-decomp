#include "common.h"
#include "m2c_ee_packed.h"

/* Names are inferred. The state advances its timer, eases a value towards a height and runs its step. */

static inline f32 LaneZ(s128 v)
{
    f32 f;
    /* matching device: move the low word of the 128-bit value to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(m2c_ee_pcpyud(v, 0)));
    return f;
}
struct Owner {
    u8 pad[0x260];
    s128 q;
};
struct X;
typedef int (X::*Fn)();
struct X {
    u8 pad[0x20];
    Owner *owner;
    u8 pad24[0xC];
    Fn fn;
    f32 time;
    u8 pad3C[0x20];
    f32 value;
};
extern f32 game_pictureTime;

/* Once per frame: counts the time in the water, moves an offset of the player smoothly to 6 units and runs the present
 * step. */
extern "C" int PlayerSwimming_update(X *self)
{
    Owner *owner = self->owner;
    self->time += game_pictureTime;
    self->value += (6.0f - LaneZ(owner->q)) * 0.3f;
    owner->q = m2c_ee_vec4_bits(0.0f, 0.0f, self->value, 0.0f);
    return (self->*self->fn)();
}
