#include "common.h"

/* Field types inferred from the flag test and the controller calls. */
struct Body {
    u8 pad0[0x48C];
    s32 flags;
};
struct Control {
    u8 pad0[4];
    Body *body;
    u8 pad8[0x54 - 8];
    s32 level;
    u8 pad58[0xA4 - 0x58];
    s32 count;
};
struct Self {
    u8 pad0[0x20];
    Body *body;
    u8 pad24[0x38 - 0x24];
    Control *control;
};

extern "C" {
s32 func_00325F08(Control *);
s32 func_00329A00(Control *);
s32 func_003299BC(Control *);
s32 func_00329930(Control *);
s32 func_003298A8(Control *);
s32 func_00343800(Body *);
s32 func_003439A0(Body *, s32);
}

/* matching device: combine the short-circuit tests into one bool. */
static inline bool CanUse(Control *control)
{
    return control->level >= 4 && !func_00343800(control->body);
}

extern "C" s32 func_0059123C(Self *self)
{
    Body *body = self->body;
    s32 result = 0;

    if (!(body->flags & 0x1000)) {
        if (func_00325F08(self->control)) {
            result = func_00329A00(self->control);
        } else if (self->control->count <= 0 && CanUse(self->control)) {
            result = func_003299BC(self->control);
        } else if (func_003439A0(body, 5)) {
            if (func_00343800(body)) {
                result = func_00329930(self->control);
            } else {
                result = func_003298A8(self->control);
            }
        }
    }
    return result;
}
