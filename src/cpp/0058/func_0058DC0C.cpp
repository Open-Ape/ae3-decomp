#include "common.h"

namespace {
/* Layout inferred from the fade setters; the panel shows its picture with a timed fade. */
struct Fade {
    u8 pad[0x70];
    f32 time, duration;
    f32 (*curve)(f32);
    f32 value, from, to, clock;
    bool shown;
};
struct Panel {
    u8 pad[0x34];
    Fade *fade;
    u8 pad38[0x48];
    bool open;
};
struct Self { u8 pad[0x38]; Panel *panel; };

/* matching device: preserve operand order in the scalar minimum. */
static inline f32 least(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}
}

extern "C" {
f32 func_0057F64C(f32);
void func_0033C35C(Fade *, s32);
void func_0033C498(Fade *);
s32 func_00328D10(Panel *);

/* Restart the fade towards the shown or hidden value over 0.3 seconds. */
static inline void show(Fade *fade, bool on)
{
    func_0033C35C(fade, 1);
    f32 zero = 0.0f;
    f32 duration = 0.3f;
    fade->time = zero;
    fade->shown = on;
    fade->from = fade->value;
    fade->clock = zero;
    fade->duration = duration;
    fade->time = least(zero, duration);
    fade->curve = func_0057F64C;
    fade->to = 1.0f;
}
static inline void hide(Fade *fade, bool on)
{
    f32 zero = 0.0f;
    f32 duration = 0.3f;
    fade->from = fade->value;
    fade->shown = on;
    fade->time = zero;
    fade->curve = func_0057F64C;
    fade->to = zero;
    fade->duration = duration;
    fade->time = least(zero, duration);
}
static inline void open(Panel *panel, bool on)
{
    Fade *fade = panel->fade;
    if (fade && !panel->open) {
        panel->open = on;
        show(fade, on);
    }
}
static inline void close(Panel *panel, bool on)
{
    Fade *fade = panel->fade;
    if (fade && panel->open != on) {
        panel->open = on;
        hide(fade, on);
    }
}

void func_0058DC0C(Self *self)
{
    if (func_00328D10(self->panel))
        open(self->panel, true);
    else
        close(self->panel, false);
    Fade *fade = self->panel->fade;
    if (fade)
        func_0033C498(fade);
}
}
