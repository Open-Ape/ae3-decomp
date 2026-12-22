// func_004CFA74: per-frame step of a prompt. It waits for a button or for about 300 frames, then fades its value
// out and marks itself done. Names are inferred from this use.
#include "common.h"

extern u32 D_006496FC; // buttons pressed this frame

static inline bool Pressed(u32 mask) { return (D_006496FC & mask) != 0; }

// The masks are grouped as the retail code combines them.
static inline bool PressedFirst() { return Pressed(0x200) | Pressed(0x40) | Pressed(0x4); }
static inline bool PressedSecond() { return Pressed(0x80) | Pressed(0x10); }
static inline bool PressedThird() { return Pressed(0x8) | Pressed(0x20) | Pressed(0x100); }
static inline s32 AnyPressed() { return PressedFirst() | PressedSecond() | PressedThird(); }

struct Prompt {
    enum { WAIT, FADE, DONE };

    s32 frames;
    s32 state;
    bool finished;
    f32 value;
    u8 pad10[8];
    s32 age;
};

extern "C" void func_004CFA74(Prompt *self)
{
    switch (self->state) {
    case Prompt::WAIT: {
        s32 pressed = AnyPressed();
        bool waiting = self->frames++ <= 300;
        bool leave = true;
        if (waiting) {
            leave = false;
            if (pressed)
                leave = true;
        }
        if (leave)
            self->state = Prompt::FADE;
        break;
    }
    case Prompt::FADE:
        self->value -= self->value * 0.14285713f;
        if (self->value < 0.01f) {
            self->finished = true;
            self->state = Prompt::DONE;
        }
        break;
    }
    self->age += self->age < 128;
}
