#include "common.h"

/* Inferred from the controller button masks, axis checks and input timers. */
struct Pad {
    u32 held, pressed;
    bool down(u32 mask) const { return (held & mask) != 0; }
    bool hit(u32 mask) const { return (pressed & mask) != 0; }
};

struct Input {
    u8 pad[0x18];
    u8 active, blocked, disabled;
    bool ready() const { return !disabled && !blocked && active; }
};

struct Mover {
    u8 pad[0x41C];
    Input *input;
    u8 pad420[0x18];
    bool action;
    u8 pad439[7];
    s32 timers[4], state, timer;
    u8 pad458[4];
    f32 time;
    u8 pad460[0x1D];
    u8 disabled;
    u8 pad47E[0x82C - 0x47E];
    s32 count;
};

extern "C" {
f32 PlayerBody_getLeftLength(Mover *);
f32 PlayerBody_getRightLength(Mover *);
u8 playerDebug_changesWithR1R2();
extern Pad pads_states, D_00649710;
extern s32 game_buildKind;
}

extern "C" s32 PlayerBody_hasInput(Mover *self, s32 query)
{
    s32 result = 0;
    if (self->disabled)
        return result;
    if (self->time <= 0.05f)
        return result;
    Pad *pad = &pads_states;
    switch (query) {
    case 0:
        return PlayerBody_getLeftLength(self) == 0.0f && PlayerBody_getRightLength(self) == 0.0f &&
               !pad->down(0x200) && !pad->down(0x100) && !pad->down(0x80) && !pad->down(0x40) &&
               !pad->down(0x400) && !pad->down(0x800) && !pad->down(0x1000) &&
               !pad->down(0x2000) && !pad->down(0x4000) && !pad->down(0x8000);
    case 1:
        return 0;
    case 2:
        return PlayerBody_getLeftLength(self) > 0.0f;
    case 3:
        return PlayerBody_getLeftLength(self) > 0.0f && self->input->ready();
    case 5:
        return self->state >= 1 && self->state <= 5;
    case 6:
        return pad->down(0x10) && pad->down(0x20) && pad->down(4) && pad->down(8);
    case 8:
        return self->count > 0;
    case 9:
        return pad->down(0x2000) || pad->down(0x4000);
    case 10:
        return pad->hit(0x1000);
    case 11:
        return self->timer > 0;
    case 13:
        return pad->down(0x1000);
    case 14:
        for (s32 i = 0; i < 4; ++i)
            if (self->timers[i] > 0)
                return 1;
        return 0;
    case 15:
        return self->timers[0] > 0;
    case 16:
        return self->timers[1] > 0;
    case 17:
        return self->timers[2] > 0;
    case 18:
        return self->timers[3] > 0;
    case 12:
    case 20:
        return pad->down(0x8000);
    case 21:
        return pad->hit(0x8000) && PlayerBody_getRightLength(self) < 0.25f;
    case 4:
    case 22:
        return PlayerBody_getRightLength(self) > 0.0f;
    case 19:
    case 23:
        return pad->hit(0x8000);
    case 24:
        return pad->down(0x1000) && pad->down(0x8000);
    case 25:
        return pad->hit(0x400);
    case 27:
        return pad->hit(0x200) | pad->hit(0x80) | pad->hit(0x100) | pad->hit(0x40) |
               pad->hit(0x400) | pad->hit(0x800) | pad->hit(0x2000) | pad->hit(0x4000);
    case 26:
    case 28:
        return pad->hit(0x800);
    case 29:
        return pad->hit(0x800) | pad->hit(0x2000) | pad->hit(0x4000);
    case 7:
    case 30: {
        bool normal = playerDebug_changesWithR1R2();
        bool second = game_buildKind != 0;
        bool held = pad->down(0x400);
        bool enabled = !normal ? !held : held != 0;
        if (query == 30) {
            if (second)
                return D_00649710.down(0x2000) && D_00649710.down(0x4000);
            bool both = pads_states.down(0x2000) && pads_states.down(0x4000);
            return both && enabled;
        }
        if (second)
            return self->action ? 1 : 0;
        return self->action && !enabled;
    }
    }
    return result;
}
