#include "common.h"

namespace {
/* Layout inferred from the attack state constructors. */
struct Settings { u8 pad[0x4C]; f32 swing, swingAlt; };
struct Manager { u8 pad[0xF0]; Settings *settings; };
struct Source { u8 pad[4]; void *id; };
struct Weapon { u8 pad[0x84]; u8 tip[0xE0 - 0x84]; u8 base[4]; };
/* The window, reach and combo fields start 0x40 bytes into the state. */
struct Swing {
    u8 pad[0x50];
    const char *effect;
    u8 pad54[4];
    bool active;
    u8 pad59[3];
    f32 start, end, scale;
    u8 pad68[0x74 - 0x68];
    s32 clip;
    u8 pad78[0xB8 - 0x78];
    f32 limit;
    u8 padBC[0xE0 - 0xBC];
    u8 *base;
    f32 speed;
    u8 padE8[0x104 - 0xE8];
    f32 low, high, power;
    u8 *tip;
    s32 kind;
    const char *combo;
    s32 level;
};
struct State {
    const char *vtable;
    u8 pad04[0x3C];
    Swing swing;
};
}

extern "C" {
extern const s128 D_0070B9E0;
extern const char D_006B2228[];
extern Manager *D_00697CF4;
extern Weapon *D_00697154;
void func_0032593C(State *, s128, void *);
s32 func_00350970();

void func_0058C400(State *self, Source *source)
{
    Swing *swing = &self->swing;
    void *id = source->id;
    func_0032593C(self, D_0070B9E0, id);
    self->vtable = D_006B2228;
    self->swing.speed = 2.0f;
    f32 low, high;
    if (func_00350970() == 0) {
        low = 53.0f;
        high = 60.0f;
    } else {
        low = 48.0f;
        high = 54.0f;
    }
    swing->active = false;
    swing->power = D_00697CF4->settings->swingAlt;
    swing->level = 1;
    swing->low = low;
    swing->high = high;
#ifdef VERSION_SCPS_15096
    swing->kind = 0x2B;
#else
    swing->kind = 0x2C;
#endif
    swing->tip = D_00697154->tip;
    swing->combo = "COM3_HR_Dush_Jump3";
    swing->effect = "fx_pl_knt_magic1";
    swing->start = 40.0f;
    swing->end = 99.0f;
    swing->scale = 0.2f;
    swing->limit = 70.0f;
    swing->clip = 0x35;
    swing->base = D_00697154->base;
}
}
