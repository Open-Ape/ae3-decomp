#include "common.h"

namespace {

/* Inferred from the direction, animation, effect and member calls. */
typedef float Vec __attribute__((vector_size(16)));
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Effect { s32 duration, frame; s128 *position; };
struct State {
    u8 pad[0x88];
    s128 *source;
    u8 pad8c[0x3C];
    Handle handle;
    bool active;
    s128 position;
};
struct Animation { Name name; s128 extra; };
struct Settings { u8 pad[0x40]; s32 active; };
struct Track { u8 pad[0x140]; Settings *settings; };
struct Actor { u8 pad[0xE0]; s128 facing; u8 gap[0x2E0]; void *sound; };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[12];
    s32 (Action::*update)();
    Vec direction;
    u8 gap50[8];
    s32 side;
};

}

extern "C" {
extern State *D_00697154;
extern const char D_0070B6C0[], D_0070B7F8[], D_0070B808[];
extern s32 (Action::*const D_0070B7F0)();
f32 func_0057F64C(f32);
void func_003452F8(Actor *, Vec, s32, f32, f32);
void func_00355A50(s128 *, Vec, f32);
s32 func_00350FA8(s32, s32);
void *func_00344DA0(void *);
Track *func_0031AF8C(void *, Animation *, s32, f32);
void func_00168838(f32, f32);
void func_00168AD8(f32, f32);
Name Octaword_fromText(const char *);
s128 func_0044BD3C(f32, f32, f32, f32);
void *func_00165518(void *, s128 *, s128, s128);
Effect *func_0016533C(Handle *);
void func_00349B2C(void *, const char *);
s32 func_00351218(Action *);

s32 func_0058B610(Action *self)
{
    Actor *actor = self->actor;
    func_003452F8(actor, self->direction, (s32)func_0057F64C, self->side * -4.0f, 0.3f);
    func_00355A50(&actor->facing, self->direction, 10.471973f);
    Animation anim;
    func_00350FA8((s32)&anim, (s32)D_0070B7F8);
    func_0031AF8C(func_00344DA0(actor), &anim, 3, 1.5f)->settings->active = 1;
    func_00168838(1.2f, 0.4f);
    func_00168AD8(1.2f, 0.6f);

    State *state = D_00697154;
    s128 *position = &state->position;
    state->active = false;
    *position = *state->source;
    Handle handle;
    Name name = Octaword_fromText(D_0070B6C0);
    func_00165518(&handle, &name.lo, state->position, func_0044BD3C(1.5f, 1.5f, 1.5f, 0.0f));
    state->handle = handle;
    func_0016533C(&state->handle)->position = position;
    Effect *effect = func_0016533C(&state->handle);
    effect->duration = 30;
    effect->frame = 0;
    func_00349B2C(&actor->sound, D_0070B808);
    self->update = D_0070B7F0;
    return func_00351218(self);
}
}
