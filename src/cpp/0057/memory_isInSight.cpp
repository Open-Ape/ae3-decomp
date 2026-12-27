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
f32 memory_getSightDistance(Obj *, s32);
void SightCone_construct(Wave *, s32, f32, f32, f32, f32);
s32 SightCone_canSeeAndDraw(Wave *, s128, s128, s128, s32, s32);

s32 memory_isInSight(Obj *self, s128 a, s128 b, s128 c, s32 mode, bool full, u8 flag, bool enabled) {
    Wave wave;

    if (self->state != 1) {
        f32 value = memory_getSightDistance(self, mode);
        f32 angle = 6.5973444f;
        if (!full) {
            angle = self->config->degrees * 0.01745329f;
        }
        f32 limit = (self->config->limit * 0.5f) <? value;
        SightCone_construct(&wave, flag, angle, value, limit, self->config->amount);
        return SightCone_canSeeAndDraw(&wave, a, b, c, enabled, 1);
    }
    return 0;
}
}
