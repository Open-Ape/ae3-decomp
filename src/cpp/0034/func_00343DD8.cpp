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
extern Pad D_006496F8;
extern f32 D_00635488;
void func_00343F70(Actor *);
s32 func_003439A0(Actor *, s32);
f32 func_0034522C(Actor *);
void func_0026F7DC(void *);

void func_00343DD8(Actor *self)
{
    if (self->field47D) {
        func_00343F70(self);
        return;
    }
    Pad *pad = &D_006496F8;
    if (func_003439A0(self, 0))
        self->field46C += D_00635488;
    else
        self->field46C = 0.0f;
    self->field82C--;
    self->field82C = maximum(self->field82C, 0);
    if (pad->isPressed(0x2000) || pad->isPressed(0x4000))
        self->field82C = 4;
    if (func_0034522C(self) >= 0.5f)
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
    func_0026F7DC(self->motion);
}
}
