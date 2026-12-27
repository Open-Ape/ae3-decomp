#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector operations. */
typedef float Vec __attribute__((vector_size(16)));

namespace {

/* Layouts inferred from the name copies and the effect handle accessors. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Attachment {
    s32 duration, frame;
    s128 *position;
};
struct Group {
    u8 pad[4];
    void **items;
    u8 pad8[0x10];
    s32 type, index;
};
struct Body {
    u8 pad[0x40C];
    Group *group;
    u8 pad410[0x7C];
    s32 flags;
    u8 pad490[0x3B0];
    s32 mode;
    u8 pad844[0x74];
    s32 state;
};
struct State { void *handler, *arg; };
struct Action {
    void (**vtable)(Action *);
    u8 pad4[0x1C];
    Body *body;
    u8 pad24[12];
    s128 position;
    u8 pad40[0x74];
    f32 start, end;
    s32 frame;
    const char *effect;
    u8 padC4[0x1C];
    f32 current, limit;
    u8 padE8[0x58];
    State state;
    u8 pad148[4];
    void *param;
    u8 pad150[0x30];
    s32 result;
};
struct Flag { u8 pad[0x34]; void *value; };
struct Item { u8 pad[0x148]; Flag *flag; };
struct Owner { u8 pad[8]; Item *item; };
struct Effect { u8 pad[4]; s32 delay; };

}

extern "C" {
extern u32 gameRandom;
extern const Name D_00712D60, D_00712D80, D_00712DA0;
extern const State CatchAction_Step_UpdateSuccess;
extern const char D_00712800[];
void *effects_playAlong(void *, s128 *, s128, s128, s128);
void *EffectHandle_playback(u16 *);
void *effects_playScaled(void *, s128 *, s128, s128);
void *EffectHandle_following(u16 *);
void CatchAction_beginGetyou(Action *);
void CatchAction_updateRank(Action *, u8);
void CatchList_giveResult(Group *, s32, void *);
void CatchAction_shiftCamera(Action *);
void CatchAction_prepareSuccess(Action *);
s32 AimTarget_getEntity(void *);
s32 getPlayer();
Owner *PlayerBody_getMotion(Body *);
f32 Random_float(void *, f32, f32);
s32 stage_isSpecter();
void Octaword_fromText(Name *, const char *);
void sound_play(Name *);
void cameras_shake(f32, f32, f32, f32);
s32 PlayerState_updateAll(Action *);

static inline void attach(Handle &handle, s128 *position)
{
    ((u8 *)EffectHandle_playback(&handle.id))[1] = 1;
    Attachment *a = (Attachment *)EffectHandle_following(&handle.id);
    a->duration = -1;
    a->frame = 0;
    ((Attachment *)EffectHandle_following(&handle.id))->position = position;
}

/* Starts the catch scene, applies the stored catch kinds to the targets and adds extra effects for the last monkey. */
s32 CatchAction_stepBeginSuccess(Action *self)
{
    /* matching device: vf0 supplies zero and the unit W lane. */
    register Vec unit asm("vf0");
    Handle handle;
    Name first, name;
    Body *body = self->body;
    CatchAction_beginGetyou(self);
    Group *group = body->group;
    body->mode = 31;
    if (group->type == 19)
        CatchAction_updateRank(self, 1);
    body->flags = 0xD3F8;
    CatchList_giveResult(group, 0, self->param);
    CatchAction_shiftCamera(self);
    CatchAction_prepareSuccess(self);
    s32 id = AimTarget_getEntity(group->items[group->index]);
    if (id != getPlayer()) {
        PlayerBody_getMotion(body)->item->flag->value = 0;
        body->state = 1;
        f32 limit = Random_float(&gameRandom, 0.2f, 0.5f);
        self->limit = limit;
        /* matching device: min.s as asm. Its link from the load costs 0 cycles, so it issues ahead of the
           limit store, which otherwise fills the load delay slot (the minsf3 pattern waits 2 cycles). */
        f32 current;
        asm("min.s %0,%1,%2" : "=f"(current) : "f"(self->current), "f"(limit));
        self->current = current;
    }
    self->vtable[9](self);
    if (stage_isSpecter()) {
        self->frame = 0;
        self->end = self->start = 1.2f;
    }
    if (self->effect) {
        f32 scale = Random_float(&gameRandom, 1.5f, 2.2f);
        /* matching device: retain the zero lane across the name and height calls. */
        f32 zero = 0.0f;
        asm("" : "+r"(zero));
        Vec up;
        up = __builtin_mips5900_vsub(13, unit, unit, up);
        up = __builtin_mips5900_vaddbc(2, unit, unit, 8, up);
        s128 dir = (s128)up;
        Octaword_fromText(&first, self->effect);
        s128 pos = self->position;
        f32 height = Random_float(&gameRandom, -10.0f, 2.0f);
        s128 xy = m2c_ee_ppacw_bits(height, zero);
        s128 zw = m2c_ee_ppacw_bits(zero, zero);
        Vec offset = (Vec)m2c_ee_ppacw(zw, xy);
        Vec point = __builtin_mips5900_vadd(15, (Vec)pos, offset, offset);
        s128 low = m2c_ee_ppacw_bits(scale, scale);
        s128 high = m2c_ee_ppacw_bits(zero, scale);
        s128 size = m2c_ee_ppacw(high, low);
        effects_playAlong(&handle, &first.lo, (s128)point, size, dir);
        attach(handle, &self->position);
    }
    s32 result = self->result;
    if (result == 2) {
        name = D_00712D60;
        sound_play(&name);
        name = D_00712D80;
        sound_play(&name);
        name = D_00712DA0;
        sound_play(&name);
        cameras_shake(-0.4f, 4.0f, 2.0f, 0.0f);
        Octaword_fromText(&name, D_00712800);
        s128 size = m2c_ee_vec4_bits(1.5f, 1.5f, 1.5f, 0);
        effects_playScaled(&handle, &name.lo, self->position, size);
        attach(handle, &self->position);
        ((Effect *)EffectHandle_playback(&handle.id))->delay = result;
    }
    __builtin_memcpy(&self->state, &CatchAction_Step_UpdateSuccess, sizeof(State));
    return PlayerState_updateAll(self);
}
}
