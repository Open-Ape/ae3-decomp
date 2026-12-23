#include "common.h"

/* The five stages and timer slots are inferred from the switch and float accesses. */
typedef struct {
    u8 pad[0x14];
    void **object;
    u8 gap[0x28];
    s32 stage;
    f32 rise, fall, limit, value;
} RoundTripPathBehavior;

void Timer_set(f32 *, f32);
f32 Timer_get(f32 *);
void Timer_advance(f32 *, f32);
void func_0037FAF0(void *, f32);
f32 func_0037FE68(void *);
f32 func_00380030(void **);
s32 func_0038003C(void *);

void RoundTripPathBehavior_onUpdate(RoundTripPathBehavior *self)
{
    switch (self->stage) {
    case 0:
        if (func_0038003C(self->object))
            self->stage = 1;
        break;
    case 1:
        Timer_advance(&self->rise, 1.0f);
        if (self->rise > self->limit)
            self->stage = 2;
        break;
    case 2: {
        f32 current;
        Timer_advance(&self->value, func_00380030(self->object));
        current = Timer_get(&self->value);
        if (func_0037FE68(self->object) < current) {
            f32 zero;
            self->stage = 3;
            Timer_set(&zero, 0.0f);
            self->fall = zero;
        }
        break;
    }
    case 3:
        Timer_advance(&self->fall, 1.0f);
        if (self->fall > self->limit)
            self->stage = 4;
        break;
    case 4:
        Timer_advance(&self->value, -func_00380030(self->object));
        if (self->value < 0.0f) {
            f32 zero;
            Timer_set(&zero, 0.0f);
            self->stage = 1;
            self->value = zero;
        }
        break;
    }
    func_0037FAF0(self->object, self->value);
}
