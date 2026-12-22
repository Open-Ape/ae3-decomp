#include "common.h"

struct Actor;
struct Weapon { u8 pad[0xC0]; u8 tip[0x10]; u8 base[4]; };
/* The part at +0x40 of a swing. */
struct Body {
    u8 pad[0xF8];
    s32 mode;
};
/* Layout shared with the other swing constructors of this module. */
struct Swing {
    /* matching device: a word like Body::mode, which places its store between the float stores. */
    s32 vtable;
    u8 pad04[0x8C];
    const char *effect;
    u8 pad94[4];
    bool playing;
    f32 volume, pitch, fade;
    u8 padA8[0x120 - 0xA8];
    u8 *base;
    u8 pad124[0x130 - 0x124];
    f32 start, end;
    u8 pad138[0x144 - 0x138];
    f32 low, high, scale;
    u8 *tip;
    u8 pad154[0x170 - 0x154];
};

extern "C" {
extern const s128 D_0070EB50;
extern Weapon *D_00697208;
extern const char D_006B2F00[], D_0070EB20[];
void *_Znwj(u32);
void func_0032593C(Swing *, s128, Actor *);
}

/* A negative end stands for the start value. */
static inline void setRange(f32 &start, f32 &end, f32 a, f32 b, f32 zero)
{
    start = a;
    end = b < zero ? a : b;
}

static inline void setUp(Swing *p, f32 start, f32 end)
{
    /* matching device: one variable serves the scale and the range test, which keeps the zero in a register. */
    f32 zero = 0.0f;
    p->playing = false;
    p->scale = zero;
    p->tip = D_00697208->tip;
    p->base = D_00697208->base;
    p->volume = 4.0f;
    p->pitch = 15.0f;
    p->fade = 1.0f;
    p->vtable = (s32)D_006B2F00;
    p->low = 10.0f;
    p->high = 12.0f;
    p->effect = D_0070EB20;
    Body *body = (Body *)((u8 *)p + 0x40);
    setRange(p->start, p->end, start, end, zero);
    body->mode = 2;
}

/* Allocates and sets up one of the swing actions of the actor. */
extern "C" Swing *func_0033613C(Actor *actor)
{
    Swing *p = (Swing *)_Znwj(sizeof(Swing));
    func_0032593C(p, D_0070EB50, actor);
    setUp(p, 33.0f, -1.0f);
    return p;
}
