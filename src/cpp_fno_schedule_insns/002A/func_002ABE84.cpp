/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
/* Set the gauge value, clamped to the current maximum; an overflow without the cheat flag resets the state. */
#include "common.h"

struct Gauge {
    u8 pad0[0x10];
    u16 value;
    u8 pad12[2];
    u8 level;
};

struct Self {
    u8 pad0[0x98];
    s32 x98;
    u8 pad9C[0xD8 - 0x9C];
    bool bD8;
    u8 padD9[0x230 - 0xD9];
    f32 shown;
    u8 pad234[0x240 - 0x234];
    s32 x240;
};

extern "C" {
extern s32 D_0064991C;
s32 func_0029157C(void);
void func_002ABE84(Self *self, u8 show, f32 v);
}

void func_002ABE84(Self *self, u8 show, f32 v)
{
    Gauge *g = (Gauge *)func_0029157C();
    s32 n = (s32)v;
    if (D_0064991C == 0 && n >= g->value + 9) {
        self->x98 = 0;
        self->x240 = 0;
        self->bD8 = true;
    }
    s32 max = g->level * 100 + 100;
    g->value = n;
    if (max <= v) {
        g->value = max;
    }
    if (show) {
        self->shown = g->value;
    }
}
