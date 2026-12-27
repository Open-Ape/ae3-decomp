/* matching device: -Os -G0 -fno-strict-aliasing preserves the retail instruction order. */
#include "common.h"
#include "name_compare.h"

struct Name {
    u128 a, b;
    Name() : a(0), b(0) {}
};

struct Actor {
    u8 pad[0x140];
    Name key;
    f32 value;
    u8 pad164[0x4EC];
    f32 output;
};
struct RangeSwitch_State_none { u8 pad[0x14]; Actor *actor; };
extern "C" void Timer_advance(f32 *, f32);
/* Lets the animation of a stage object without special behaviour run on, if it has one. */
extern "C" void RangeSwitch_State_none_onUpdate(RangeSwitch_State_none *self)
{
    Actor *actor = self->actor;
    f32 *out = &actor->output;
    Name empty;
    s32 same = emptyName(actor->key.a) && emptyName(actor->key.b);

    s32 diff = same ^ 1;
    /* matching device: invert the predicate before the branch. */
    __asm__("" : "+r"(diff));
    if (diff)
        Timer_advance(out, actor->value);
}
