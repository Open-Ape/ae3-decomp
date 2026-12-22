#include "common.h"

namespace {
/* Layout inferred from the attack state constructors; fNNN fields are only cleared here. */
struct Settings { u8 pad[0x4C]; f32 swing, swingAlt; };
struct Manager { u8 pad[0xF0]; Settings *settings; };
struct Source { u8 pad[4]; void *id; };
struct Weapon { u8 pad[0x84]; u8 tip[0xE0 - 0x84]; u8 base[4]; };
struct State {
    const char *vtable;
    u8 pad04[0x8C];
    const char *effect;
    u8 pad94[4];
    bool active;
    u8 pad99[3];
    f32 start, end, scale;
    u8 padA8[0x120 - 0xA8];
    u8 *base;
    f32 speed;
    u8 pad128[0x144 - 0x128];
    f32 low, high, power;
    u8 *tip;
    s32 kind;
    const char *combo;
    s32 level;
    u8 pad160[8];
    Source *source;
    u8 pad16C[0x178 - 0x16C];
    s32 count;
    f32 time;
    f32 limit;
    s32 f184; f32 f188, f18C, f190, f194, f198; s32 f19C; f32 f1A0, f1A4, f1A8;
    s16 hitA, hitB;
};
}

extern "C" {
extern const s128 D_0070B990;
extern const char D_006B2250[];
extern Manager *D_00697CF4;
extern Weapon *D_00697154;
void func_0032593C(State *, s128, void *);

void func_0058C2C4(State *self, Source *source)
{
    func_0032593C(self, D_0070B990, source->id);
    self->time = 0.0f;
    self->limit = 0.0f;
    self->speed = 2.0f;
    self->f188 = 0;
    self->f18C = 0;
    self->f190 = 0;
    self->f194 = 0;
    self->f198 = 0;
    self->f1A0 = 0;
    self->f1A4 = 0;
    self->f1A8 = 0;
    self->vtable = D_006B2250;
    self->source = source;
    self->power = D_00697CF4->settings->swing;
    self->low = 16.0f;
    self->high = 33.0f;
    self->count = 0;
#ifdef VERSION_SCPS_15096
    self->kind = 0x2C;
#else
    self->kind = 0x2D;
#endif
    self->f184 = 0;
    self->combo = "COM3_HR_Dush_Jump3";
    self->f19C = 0;
    self->hitA = -1;
    self->hitB = -1;
    self->tip = D_00697154->tip;
    self->end = 60.0f;
    self->start = self->time;
    self->active = false;
    self->effect = "fx_pl_knt_magic2";
    self->scale = 1.0f;
    self->base = D_00697154->base;
    self->level = 1;
}
}
