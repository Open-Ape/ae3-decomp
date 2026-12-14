#include "common.h"

struct Timers {
    u8 pad[0x10];
    f32 limit[4], value[4];
    bool forward, reverse;
};

extern "C" void func_004E4E58(Timers *self)
{
    if (self->forward) {
        if (self->limit[0] <= self->value[0]) {
            self->value[0] = self->limit[0];
            self->forward = false;
        } else {
            self->value[0] += 1.0f;
        }
    } else if (self->reverse) {
        if (self->value[0] <= 2.0f)
            self->value[0] = 0.0f;
        else
            self->value[0] -= 2.0f;
    }
    if (!self->forward & !self->reverse) {
        if (self->limit[1] <= self->value[1])
            self->value[1] = 0.0f;
        else
            self->value[1] += 1.0f;
    }
    if (self->limit[2] <= self->value[2])
        self->value[2] = 0.0f;
    else
        self->value[2] += 1.0f;
    if (self->limit[3] <= self->value[3])
        self->value[3] = 0.0f;
    else
        self->value[3] += 1.0f;
}
