/* matching device: -Os -G0 -fno-strict-aliasing preserves the retail instruction order. */
#include "common.h"
#include "mmi.h"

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
struct State_none_006B64E8 { u8 pad[0x14]; Actor *actor; };
extern "C" void Timer_advance(f32 *, f32);
extern "C" void State_none_006B64E8_onUpdate(State_none_006B64E8 *self)
{
    Actor *actor = self->actor;
    f32 *out = &actor->output;
    Name empty;
    s32 same = EQ128_ZERO(actor->key.a) && EQ128_ZERO(actor->key.b);

    s32 diff = same ^ 1;
    /* matching device: invert the predicate before the branch. */
    __asm__("" : "+r"(diff));
    if (diff)
        Timer_advance(out, actor->value);
}
