/* Per-frame update of an actor's input timers. The pad bits and field names are inferred. */
#include "common.h"

typedef int Words __attribute__((vector_size(16)));

static inline s32 maximum(s32 a, s32 b)
{
    Words r;
    /* matching device: pmaxw and the low word of its result have no C form. */
    asm("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    asm("sll %0,%1,0" : "=r"(a) : "r"(r));
    return a;
}

/* Layouts and names inferred from the accesses below. */
struct Pad {
    s32 held, pressed;

    bool isHeld(s32 mask) const { return (held & mask) != 0; }
    bool isPressed(s32 mask) const { return (pressed & mask) != 0; }
};

struct Buttons {
    u8 down[4];
} __attribute__((aligned(4)));

struct Actor {
    u8 pad[0x424];
    u8 motion[0x440 - 0x424];
    s32 buttonTime[4];
    s32 field450, heldTime, releasedTime;
    u8 pad45C[0x46C - 0x45C];
    f32 field46C;
    u8 pad470[0x47D - 0x470];
    u8 field47D;
    u8 pad47E[0x82C - 0x47E];
    s32 field82C;
};

extern "C" {
extern Pad pads_states;
extern f32 game_pictureTime;
void PlayerBody_clearInput(Actor *);
s32 PlayerBody_hasInput(Actor *, s32);
f32 PlayerBody_getRightLength(Actor *);
void ButtonPair_update(void *);

void PlayerBody_readInput(Actor *self)
{
    if (self->field47D) {
        PlayerBody_clearInput(self);
        return;
    }
    Pad *pad = &pads_states;
    if (PlayerBody_hasInput(self, 0))
        self->field46C += game_pictureTime;
    else
        self->field46C = 0.0f;
    self->field82C--;
    self->field82C = maximum(self->field82C, 0);
    if (pad->isPressed(0x2000) || pad->isPressed(0x4000))
        self->field82C = 4;
    if (PlayerBody_getRightLength(self) >= 0.5f)
        self->field450++;
    else
        self->field450 = 0;
    bool held = pad->isHeld(0x1000);
    if (held) {
        self->heldTime = 4;
        self->releasedTime = 0;
    } else {
        self->heldTime = maximum(self->heldTime - 1, 0);
        self->releasedTime++;
    }
    Buttons buttons, pressed;
    pressed.down[0] = pad->isPressed(0x200);
    pressed.down[1] = pad->isPressed(0x80);
    pressed.down[2] = pad->isPressed(0x100);
    pressed.down[3] = pad->isPressed(0x40);
    buttons = pressed;
    for (s32 i = 0; i < 4; i++) {
        if (buttons.down[i])
            self->buttonTime[i] = 8;
        else
            self->buttonTime[i] = maximum(self->buttonTime[i] - 1, 0);
    }
    ButtonPair_update(self->motion);
}
}
