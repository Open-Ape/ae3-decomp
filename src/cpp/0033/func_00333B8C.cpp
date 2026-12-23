// Picks the swing action for the actor: slide swing, jump swing, or a ground swing from func_003339C8.
#include "common.h"

struct Settings { u8 pad[0x24]; f32 slideRate; u8 pad28[4]; f32 jumpRate; };
struct Game { u8 pad[0xF0]; Settings *settings; };
struct Stick { u8 pad[0xD8]; s32 level; };
struct Actor {
    u8 pad[0x41C];
    Stick *stick;
    u8 pad420[0x84C - 0x420];
    s32 mode;
    u8 solo;
};
/* The part at +0x40 of a swing. */
struct Body {
    u8 pad[0xF8];
    s32 mode;
};
struct Swing {
    const char *vtable;
    u8 pad04[0x8C];
    void *sound;
    u8 pad94[4];
    bool playing;
    f32 volume, pitch, fade;
    u8 padA8[0x10];
    s8 active;
    u8 padB9[0x4B];
    s32 count, limit;
    u8 pad10C[0x18];
    f32 initial, delay, f12C, start, end;
    u8 pad138[0xC];
    f32 low, high, scale;
    u8 *data;
    s32 voiceLine;
    const char *soundName;
    s32 step;
    u8 pad160[8];
    s32 state;
    u8 pad16C[4];
};

static inline void setRange(f32 &start, f32 &end, f32 a, f32 b)
{
    start = a;
    end = b < 0.0f ? a : b;
}
extern "C" {
extern const s128 D_0070E0C0, D_0070E0D0;
extern Game *D_00697CF4;
extern u8 *D_006971D8;
extern const char D_006B2B10[], D_006B2AE8[], D_0070E0E0[];
void *_Znwj(u32);
void func_0032593C(Swing *, s128, Actor *);
s32 func_0033CB9C(Actor *);
void *func_00349604();
s32 func_00344CF4(Actor *);
s32 func_00344CAC(Actor *);
s32 func_00344C58(Actor *);
f32 func_0034522C(Actor *);
Swing *func_003339C8(Actor *, u8, u8);

struct Owner { u8 pad[0x20]; Actor *actor; };

Swing *func_00333B8C(Owner *owner)
{
    Swing *result = 0;
    Actor *actor = owner->actor;
    if (func_00344CF4(actor)) {
        Swing *p = (Swing *)_Znwj(sizeof(Swing));
        func_0032593C(p, D_0070E0C0, actor);
        p->vtable = D_006B2B10;
        p->state = func_0033CB9C(actor);
        p->delay = 0.0f;
        p->initial = 2.0f;
        p->limit = 1;
        p->scale = D_00697CF4->settings->slideRate;
        p->count = 1;
        p->low = 8.0f;
        p->high = 14.0f;
        p->data = D_006971D8 + 0xC0;
        p->voiceLine = 3;
        p->soundName = D_0070E0E0;
        p->active = 1;
        p->sound = func_00349604();
        p->volume = 6.0f;
        p->step = 3;
        p->playing = 0;
        p->pitch = -1.0f;
        p->fade = 0.1f;
        result = p;
    } else if (func_00344CAC(actor)) {
        Swing *p = (Swing *)_Znwj(sizeof(Swing));
        Body *body = (Body *)((u8 *)p + 0x40);
        func_0032593C(p, D_0070E0D0, actor);
        p->vtable = D_006B2AE8;
        p->scale = D_00697CF4->settings->jumpRate;
        p->limit = 1;
        p->count = 1;
        p->low = 9.0f;
        p->high = 99.0f;
        p->voiceLine = 3;
        p->data = D_006971D8 + 0xC0;
        p->soundName = D_0070E0E0;
        p->sound = func_00349604();
        p->playing = 0;
        p->volume = 6.0f;
        p->step = 2;
        p->pitch = -1.0f;
        p->fade = 0.1f;
        p->f12C = 10.0f;
        setRange(p->start, p->end, 33.0f, -1.0f);
        body->mode = 2;
        result = p;
    } else if (func_0034522C(actor) > 0.9f && actor->stick->level >= 4 && actor->mode != 1 && !actor->solo) {
        result = func_003339C8(actor, 0, 1);
    } else if (func_00344C58(actor)) {
        result = func_003339C8(actor, 0, 0);
    }
    return result;
}
}
