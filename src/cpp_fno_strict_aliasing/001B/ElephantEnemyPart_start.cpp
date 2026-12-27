#include "common.h"
/* matching device: new folder src/cpp_fno_strict_aliasing/001B (build.flags -Os -G0 -fno-strict-aliasing); retail reloads count and thing after the float stores */

struct Thing_001B4978 {
    u8 pad0[0x28];
    f32 unk28;
    u8 pad2C[0x38 - 0x2C];
    f32 unk38;
    u8 pad3C[0x54 - 0x3C];
    f32 unk54;
    u8 pad58[0x60 - 0x58];
    f32 unk60;
    u8 pad64[0x6C - 0x64];
    f32 unk6C;
    u8 pad70[0x7C - 0x70];
    f32 unk7C;
};
struct Val_001B4978 {
    f32 x;
    f32 y;
};
struct Sub_001B4978 {
    u8 pad0[0x20];
    Val_001B4978 *vals;
    s32 count;
    void Set(s32 i, f32 v)
    {
        if (i < count) {
            vals[i].x = v;
        }
    }
};
struct Ent_001B4978 {
    u8 pad0[0x2C];
    Thing_001B4978 *thing;
    u8 pad30[0x690 - 0x30];
    Sub_001B4978 sub;
    u8 pad6B8[0x6E4 - 0x6B8];
    f32 unk6E4;
    u8 pad6E8[0x9DC - 0x6E8];
    Thing_001B4978 *unk9DC;
    u8 pad9E0[0xDC4 - 0x9E0];
    f32 unkDC4;
};
struct Obj_001B4978 {
    u8 pad0[0x4];
    Ent_001B4978 *ent;
};
struct Global_001B4978 {
    u8 pad0[0xC];
    Thing_001B4978 *thing;
    s32 unk10;
    f32 unk14;
};

extern "C" Global_001B4978 D_0063F570;
extern "C" s32 stage_isSnakeGame(void);

static inline void Set(Ent_001B4978 *e, Sub_001B4978 *s, s32 i, f32 v)
{
    if (i < e->sub.count) {
        s->vals[i].x = v;
    }
}

/* Initializes elephant and gun health and the three distance thresholds, and configures the camera outside the Snake
 * game. */
extern "C" void ElephantEnemyPart_start(Obj_001B4978 *self)
{
    if (stage_isSnakeGame() == 0) {
        Ent_001B4978 *e0 = self->ent;
        D_0063F570.unk10 = 0;
        Thing_001B4978 *t = e0->thing;
        f32 v = t->unk38;
        D_0063F570.thing = t;
        D_0063F570.unk14 = v;
    }
    Ent_001B4978 *e = self->ent;
    Thing_001B4978 *t = e->thing;
    Sub_001B4978 *s = &e->sub;
    f32 v = t->unk60;
    e->unk9DC = t;
    e->unk6E4 = v;
    e->unkDC4 = t->unk54;
    Set(e, s, 0, e->thing->unk7C);
    Set(e, s, 1, e->thing->unk6C);
    Set(e, s, 2, e->thing->unk28);
}
