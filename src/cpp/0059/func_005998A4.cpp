#include "common.h"

/* The handle is copied as four unaligned bytes. The effect retains pointers to the three vectors. */
struct Handle { u8 bytes[4]; };
struct Name { s128 lo, hi; };
struct Record { s32 kind, value; s128 *position, *a, *b; };
struct Effect {
    u8 pad[0x80];
    s128 pos;
    u8 pad90[8];
    f32 rate;
    u8 pad9C[4];
    s128 a, b;
    Handle handle;
    bool active;
};
struct State { u8 pad[0xD8]; s32 count; };
struct Actor {
    u8 pad[0x330];
    f32 speed;
    u8 pad334[0x9C];
    u8 sound[0x4C];
    State *state;
};
struct Self { u8 pad[0x20]; Actor *actor; u8 pad24[0x4C]; s32 timer; };

extern "C" {
extern Effect *D_006971E0;
extern const char D_0070E678[];
extern f32 D_00635484;
void func_00165220(Handle *);
void Octaword_fromText(Name *, const char *);
Handle *func_00165578(Handle *, Name *, s128);
Record *func_0016533C(Handle *);
void func_00349EC8(void *, s32, f32);

void func_005998A4(Self *self, f32 rate)
{
    Actor *actor = self->actor;
    if (--self->timer == 0) {
        Handle handle;
        Name key;
        self->timer = (s32)(D_00635484 * 30.499998f * 0.016666666f);
        Effect *effect = D_006971E0;
        Handle *h = &effect->handle;
        s128 *pos = &effect->pos;
        func_00165220(h);
        Octaword_fromText(&key, D_0070E678);
        func_00165578(&handle, &key, *pos);
        *h = handle;
        Record *r = func_0016533C(h);
        r->value = 0;
        r->kind = -1;
        func_0016533C(h)->position = pos;
        func_0016533C(h)->a = &effect->a;
        func_0016533C(h)->b = &effect->b;
        if (actor->speed > 30.0f)
            func_00349EC8(actor->sound, 8, 0.8f);
    }
    D_006971E0->rate = rate;
    D_006971E0->active = actor->state->count > 0;
}
}
