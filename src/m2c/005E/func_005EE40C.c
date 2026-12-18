#include "common.h"

/* The five stages and timer slots are inferred from the switch and float accesses. */
typedef struct {
    u8 pad[0x14];
    void **object;
    u8 gap[0x28];
    s32 stage;
    f32 rise, fall, limit, value;
} State;

void func_0037A6DC(f32 *, f32);
f32 func_0037A6E4(f32 *);
void func_0037A738(f32 *, f32);
void func_0037FAF0(void *, f32);
f32 func_0037FE68(void *);
f32 func_00380030(void **);
s32 func_0038003C(void *);

void func_005EE40C(State *self)
{
    switch (self->stage) {
    case 0:
        if (func_0038003C(self->object))
            self->stage = 1;
        break;
    case 1:
        func_0037A738(&self->rise, 1.0f);
        if (self->rise > self->limit)
            self->stage = 2;
        break;
    case 2: {
        f32 current;
        func_0037A738(&self->value, func_00380030(self->object));
        current = func_0037A6E4(&self->value);
        if (func_0037FE68(self->object) < current) {
            f32 zero;
            self->stage = 3;
            func_0037A6DC(&zero, 0.0f);
            self->fall = zero;
        }
        break;
    }
    case 3:
        func_0037A738(&self->fall, 1.0f);
        if (self->fall > self->limit)
            self->stage = 4;
        break;
    case 4:
        func_0037A738(&self->value, -func_00380030(self->object));
        if (self->value < 0.0f) {
            f32 zero;
            func_0037A6DC(&zero, 0.0f);
            self->stage = 1;
            self->value = zero;
        }
        break;
    }
    func_0037FAF0(self->object, self->value);
}
