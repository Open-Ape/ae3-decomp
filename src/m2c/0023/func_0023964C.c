#include "common.h"

/* A spinning effect: state 1 turns slowly and pulses, state 2 spins fast for 1.5 s and returns to state 1.
   Names are inferred. */
typedef struct {
    s32 state;
    f32 angle;
    f32 scale;
    f32 pulse;
    f32 time;
} Spinner;

extern f32 D_00635488;
f32 func_00239590(f32, f32, f32);

void func_0023964C(Spinner *self)
{
    f32 step = D_00635488;

    self->time += step;
    switch (self->state) {
    case 0:
        break;
    case 1:
        if (self->time >= 1.0f)
            self->time -= 1.0f;
        self->angle += D_00635488 * 2.0943949f;
        self->pulse = func_00239590(0.25f, 0.75f, self->time);
        self->scale = self->pulse * 0.5f + 1.0f;
        break;
    case 2:
        if (self->time > 0.083f) {
            self->angle += D_00635488 * 37.699112f;
            if (self->time > 1.5f) {
                self->state = 1;
                self->time = 0.0f;
            }
        }
        self->pulse = func_00239590(0.05f, 0.333f, self->time);
        self->scale = self->pulse + 1.0f;
        break;
    }
    if (self->angle < -3.1415927f)
        self->angle += 6.2831855f;
    if (self->angle > 3.1415927f)
        self->angle -= 6.2831855f;
}
