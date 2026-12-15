#include "common.h"

struct State {
    u8 pad[0x40];
    int f40;
    s16 f44, f46;
    bool flag;
    int f4C, f50, f54;
};

extern "C" void func_00597C70(State *self)
{
    /* matching device: retain the single-element initialization loop */
    int i = 1;
    while (--i != -1) {
    }
    self->f40 = 0;
    self->f44 = -1;
    self->f46 = -1;
    self->flag = false;
    self->f4C = 0;
    self->f50 = 0;
    self->f54 = 0;
}
