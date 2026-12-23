/* matching device: -O2 -G0 for the EE instruction schedule. */
#include "common.h"
typedef struct { s128 lo, hi; } Name;

typedef struct {
    u8 pad[0x4C];
    f32 time, last;
    s32 frames;
    u8 active;
    u8 pad59[3];
    f32 phase;
    u8 pad60[8];
    s32 timer;
} State;

extern const char D_0071E5C0[];
s32 func_00394338(State *, s128, s128);
void func_00394694(State *, f32);
Name Octaword_fromText(const char *);
s32 func_00362178(const Name *);

void func_00394A0C(State *self, s128 a, s128 b, f32 step)
{
    Name sound;
    if (self->active) {
        if (func_00394338(self, a, b)) {
            self->frames = 180;
            self->time += self->phase * step;
            self->last = self->time;
            func_00394694(self, self->time);
            self->time = (1.0f - self->phase) * step;
            sound = Octaword_fromText(D_0071E5C0);
            func_00362178(&sound);
        } else if (func_00394338(self, b, a)) {
            self->time = 0.0f;
            self->active = 0;
        } else {
            self->time += step;
        }
    } else if (func_00394338(self, a, b)) {
        self->active = 1;
        self->time = (1.0f - self->phase) * step;
        sound = Octaword_fromText(D_0071E5C0);
        func_00362178(&sound);
    }
    if (self->timer > 0)
        self->timer--;
}
