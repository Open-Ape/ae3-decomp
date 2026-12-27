#include "common.h"

struct Rec {
    s32 id;
    struct { s8 a, b, c; } abc;
    u8 pad7[9];
    u128 q10;
    f32 f20;
    u8 pad24[0xC];
    u128 q30;
    f32 f40;
};

/* Copies flags, position, size, colour and the remaining level from one fading marker to another; used when the marker
 * moves to a new place in the list of debug shapes. */
extern "C" Rec *DebugPrimitive_FadingMarker_assign(Rec *self, const Rec *o)
{
    self->abc = o->abc;
    self->q10 = o->q10;
    self->f20 = o->f20;
    self->q30 = o->q30;
    self->f40 = o->f40;
    return self;
}
