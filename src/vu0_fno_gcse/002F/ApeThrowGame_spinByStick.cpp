/* Turns the swings of a stick into a push on the current pair of parts. */
/* matching device: the folder's -fno-gcse keeps the second reads of the set and the pad table. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));

/* Layouts inferred from the accesses below. */
struct Pad {
    u8 pad0[0xB0];
    Vec stick;
    u8 padC0[0x10];
    f32 tilt;
    bool swinging;
    s32 count;
    s32 clockwise;
    u8 padE0[0x10];
};

struct Tuning {
    s32 pad0;
    f32 weight;
    u8 pad8[12];
    f32 bonus;
    s32 pad18;
};

struct Slot { u16 pad0, pad2; };

struct Loadout {
    Slot name;
    struct { u16 tool, wheel; } slot[4];
};

struct Self {
    u8 pad0[0x165C];
    Loadout *loadout;
    u8 pad1660[8];
    s32 set;
    u8 pad166C[0x90];
    f32 idle;
    s32 count;
    f32 interval;
    f32 direction, turn;
    u8 pad1710[0x10];
    Vec heading;
    f32 rate, lean, strain, angle;
    u8 pad1740[0x90];
    s32 mode;
};

extern "C" {
extern f32 game_pictureRate;
extern Pad stickInputs[];
extern Tuning D_00696690[];
void ApeThrowGame_addSpin(Self *, f32, f32, f32);
}

static inline Vec scaled(Vec v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline f32 absf(f32 x)
{
    f32 r;
    /* matching device: the absolute value is one asm instruction, which keeps the negation next to it. */
    asm("abs.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

/* Returns -1 to 2: idle, tired, swinging and stopped. */
extern "C" s32 ApeThrowGame_spinByStick(Self *self)
{
    s32 result = -1;
    s32 set = self->set;
    Pad *pad = &stickInputs[set];
    if (pad->swinging) {
        f32 interval;
        if (pad->count > self->count && (interval = self->interval) != 0.0f) {
            f32 turn = self->turn;
            if (turn <= 0.0f)
                self->direction = pad->clockwise * 2 - 1;
            f32 push = game_pictureRate / interval * 0.25f;
            f32 diff = push - turn;
            self->heading = add(self->heading, scaled(pad->stick, diff));
            if (diff > 0.0f) {
                f32 drag;
                if (self->mode == 1 || self->mode == 5)
                    drag = 0.0f;
                else
                    drag = D_00696690[self->loadout->slot[set].wheel + 8].weight;
                Tuning *tool = &D_00696690[self->loadout->slot[set].tool];
                f32 gain = (tool->weight * 0.0009999999f + 0.05f - drag * 0.0009999999f) >? 0.025f;
                /* matching device: the bonus and the last factor share one variable. */
                f32 part;
                if (self->strain < 10.0f) {
                    part = tool->bonus * 0.0009999999f;
                    gain += part;
                }
                part = push - turn;
                push = part * gain;
            } else {
                push = diff * 0.15f;
            }
            if (self->direction != (f32)(stickInputs[self->set].clockwise * 2 - 1))
                push = -absf(push) * 1.5f;
            ApeThrowGame_addSpin(self, push, push, 0.7f);
            self->interval = 0.0f;
            self->count = stickInputs[self->set].count;
        }
        result = 1;
    } else {
        if (pad->tilt == 0.0f) {
            if (self->idle > 1.0f)
                result = 0;
            else
                self->idle += 1.0f;
        } else {
            self->idle = 0.0f;
        }
        if (stickInputs[set].count != 0) {
            self->interval += 1.0f;
            if (result == -1)
                result = 1;
        } else {
            ApeThrowGame_addSpin(self, 0.0f, 0.0f, 0.7f);
            self->count = 0;
            if (result == -1)
                result = 2;
        }
    }
    ApeThrowGame_addSpin(self, 0.0f, 0.0f, 1.0f);
    return result;
}
