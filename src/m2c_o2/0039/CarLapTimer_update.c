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
s32 CarLapTimer_crossesLine(State *, s128, s128);
void CarLapTimer_addLapTime(State *, f32);
Name Octaword_fromText(const char *);
s32 sound_play(const Name *);

/* Runs the lap time while the player drives: starts and counts laps at the finish line and stops when the car crosses
 * it backwards. */
void CarLapTimer_update(State *self, s128 a, s128 b, f32 step)
{
    Name sound;
    if (self->active) {
        if (CarLapTimer_crossesLine(self, a, b)) {
            self->frames = 180;
            self->time += self->phase * step;
            self->last = self->time;
            CarLapTimer_addLapTime(self, self->time);
            self->time = (1.0f - self->phase) * step;
            sound = Octaword_fromText(D_0071E5C0);
            sound_play(&sound);
        } else if (CarLapTimer_crossesLine(self, b, a)) {
            self->time = 0.0f;
            self->active = 0;
        } else {
            self->time += step;
        }
    } else if (CarLapTimer_crossesLine(self, a, b)) {
        self->active = 1;
        self->time = (1.0f - self->phase) * step;
        sound = Octaword_fromText(D_0071E5C0);
        sound_play(&sound);
    }
    if (self->timer > 0)
        self->timer--;
}
