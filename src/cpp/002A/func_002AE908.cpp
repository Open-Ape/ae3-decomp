#include "common.h"

struct State {
    void *model;
    bool active;
    s32 counter;
    f32 duration;
    u8 pad10[0x30];
    s32 index;
    u8 pad44[0x10];
    s32 offsets[4];
    f32 scale, value;
    bool flag;
};
extern "C" int func_0029157C();

extern "C" void func_002AE908(State *self, int mode)
{
    ((u8 *)func_0029157C())[1] = mode;
    self->counter = 0;
    self->duration = 240.0f;
    self->active = false;
    self->index = 0;
    self->scale = 0.001f;
    for (s32 i = 0; i < 4; ++i) {
        s32 *values = self->offsets;
        values[i] = 7 * i;
    }
    self->flag = false;
}
