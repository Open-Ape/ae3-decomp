#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables normalization and scaling. */
typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0.w provides the numerator for the reciprocal square root. */
register Vec unit asm("vf0");

namespace {

/* Inferred from the position, direction, sound and action updates. */
struct Name { s128 lo, hi; };
struct Handle { u16 id, generation; };
struct Body {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x2C];
    f32 height;
    u8 pad60[0x288];
    u8 state[0xE8];
    Body *sound;
    u8 pad3D4[0xB8];
    u32 flags;
    u8 pad490[0x3B0];
    s32 mode;
};
struct Action;
struct Methods { u8 pad[0x3C]; void (*reset)(Action *); };
struct Action {
    Methods *vt;
    u8 pad[0x1C];
    Body *body;
    u8 pad24[12];
    Vec target;
    u8 pad40[0x100];
    s32 (Action::*update)();
    u8 pad148[8];
    u8 active;
    u8 pad151[0x2F];
    s32 kind;
};
struct View;
struct ViewMethods { u8 pad[12]; void (*turn)(View *, s32, s128, f32); };
struct View { ViewMethods *vt; };

static inline s128 setY(s128 v, f32 y)
{
    s128 lo;
    /* matching device: replace the second word without converting the scalar. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

static inline Vec normalize(Vec v)
{
    Vec sq = __builtin_mips5900_vmul(15, v, v, v);
    sq = __builtin_mips5900_vaddbc(11, sq, sq, 2, sq);
    sq = __builtin_mips5900_vaddbc(15, sq, sq, 4, sq);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, sq, 1));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

}

extern "C" {
extern u32 gameRandom;
extern const char D_00712ED0[], D_00712978[], D_007129B8[], D_00712EE8[];
extern s32 (Action::*const D_00712D18)();
void PlayerFace_setMood(void *, s32);
void CatchAction_endGetyou(Action *, u8);
void PlayerEffects_playSoundAtBody(Body **, const char *);
f32 Random_nextFloat(void *);
View *playerCamera_findInterface();
void PlayerEffects_playSound(void *, const char *);
f32 Random_float(void *, f32, f32);
Name Octaword_fromText(const char *);
void *effects_playScaled(void *, s128 *, s128, s128);
void cameraPunch_start(f32, f32, f32);
void screenDarkness_start(f32, f32);
void screenGhost_start(f32, f32);
void screenGhost_setRandomScale(f32, f32);
void cameras_shake(f32, f32, f32, f32);
s32 PlayerState_updateAll(Action *);

/* Begins the end of a catch that did not work: face and sound, and after a special escape shakes, darkness and other
 * sounds. */
s32 CatchAction_stepBeginFailure(Action *self)
{
    Body *body = self->body;
    body->mode = 31;
    PlayerFace_setMood(body->state, 11);
    if (self->active)
        CatchAction_endGetyou(self, 0);
    self->vt->reset(self);
    PlayerEffects_playSoundAtBody(&body->sound, D_00712ED0);
    if (self->kind == 3) {
        Vec pos = (Vec)setY(body->position, body->height);
        Vec delta = __builtin_mips5900_vsub(15, self->target, pos, pos);
        Vec dir = normalize((Vec)setY((s128)delta, 0.0f));
        if (Random_nextFloat(&gameRandom) > 0.8f) {
            Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
            /* matching device: return the negated direction in vf1 for the transfer to s0. */
            register Vec neg asm("vf1") = __builtin_mips5900_vsub(15, zero, dir, zero);
            /* matching device: constrain the live result at the transfer. */
            asm("" : "+j"(neg));
            dir = neg;
        }
        View *view = playerCamera_findInterface();
        view->vt->turn(view, 1, (s128)dir, 1.04719734f);
        PlayerEffects_playSound(&body->sound, D_00712978);
        PlayerEffects_playSound(&body->sound, D_007129B8);

        f32 scale = Random_float(&gameRandom, 0.8f, 1.2f);
        Handle handle;
        Name name = Octaword_fromText(D_00712EE8);
        Vec size = (Vec)m2c_ee_vec4_bits(0.3f, 1.5f, 0.3f, 0.0f);
        size = __builtin_mips5900_vmulf(15, size, scale, size);
        effects_playScaled(&handle, &name.lo, (s128)self->target, (s128)size);
        cameraPunch_start(1.0f, 0.0f, -8.0f);
        screenDarkness_start(0.5f, 0.3f);
        screenGhost_start(2.0f, 0.5f);
        screenGhost_setRandomScale(1.2f, 1.25f);
        cameras_shake(0.8f, 3.0f, 2.0f, 0.0f);
    }
    body->flags &= ~0x100;
    self->update = D_00712D18;
    return PlayerState_updateAll(self);
}
}
