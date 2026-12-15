#include "common.h"

struct Gauge {
    s32 on;
    f32 value;
    f32 pad8;
    f32 speed;
    f32 pad10;
};

struct Obj {
    u8 pad0[0x14];
    bool done;
    u8 pad15[0x30 - 0x15];
    Gauge gauge[3];
};


static inline f32 Clamp(f32 v, const f32 &lo, const f32 &hi)
{
    return (v >? lo) <? hi;
}

extern "C" void func_0033C9FC(Obj *o)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        /* step through the gauges by byte offset */
        Obj *p = (Obj *)((u8 *)o + i * sizeof(Gauge));
        if (p->gauge[0].on)
            p->gauge[0].value = Clamp(p->gauge[0].value + p->gauge[0].speed, 0.0f, 1.0f);
    }
    o->done = true;
}
