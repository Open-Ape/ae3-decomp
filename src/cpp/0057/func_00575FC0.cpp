#include "common.h"

/* Layout inferred from the wave initializer and its configuration loads. */
struct Wave {
    f32 angle, value, b, c, d;
    u8 flag;
    bool active;
};

struct Config {
    u8 pad[0x37C];
    f32 degrees;
    f32 amount;
    u8 pad384[0x2C];
    f32 limit;
};

struct Obj {
    Config *config;
    u8 pad[8];
    s32 state;
};

extern "C" {
f32 func_00575F18(Obj *, s32);
void func_00235B20(Wave *, s32, f32, f32, f32, f32);
s32 func_00235D04(Wave *, s128, s128, s128, s32, s32);

s32 func_00575FC0(Obj *self, s128 a, s128 b, s128 c, s32 mode, bool full, u8 flag, bool enabled) {
    Wave wave;

    if (self->state != 1) {
        f32 value = func_00575F18(self, mode);
        f32 angle = 6.5973444f;
        if (!full) {
            angle = self->config->degrees * 0.01745329f;
        }
        f32 limit = (self->config->limit * 0.5f) <? value;
        func_00235B20(&wave, flag, angle, value, limit, self->config->amount);
        return func_00235D04(&wave, a, b, c, enabled, 1);
    }
    return 0;
}
}
