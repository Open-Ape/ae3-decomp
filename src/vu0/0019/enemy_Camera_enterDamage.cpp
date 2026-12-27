/* matching device: -mvu0-use-vf1-vf31 enables VU0 register allocation. */
#include "m2c_ee_packed.h"

struct Name { s128 lo, hi; };
struct Handler { const void *ops; };

/* Layouts inferred from the constructor guards, the timer resets and the stored positions. */
struct Body { u8 pad[0x40]; s128 position; };
struct Clips { u8 pad[8]; s32 third; };
struct Model { u8 pad[0x38]; Clips *clips; s32 count; };
struct Self {
    u8 pad[0x1C];
    Body *body;
    u8 pad20[0x90 - 0x20];
    Model *model;
    u8 pad94[0x400 - 0x94];
    u8 fade[0x45C - 0x400];
    s32 fadeMode;
    f32 fadeTime, fadeRate;
    s8 fadeDone, fadeFlag;
    u8 pad46A[2];
    f32 fadeValue;
    u8 pad470[8];
    s32 firstTime;
    u8 pad47C[8];
    u8 first[0x578 - 0x484];
    struct Clip {
        u8 pad[0x20];
        s32 id, frame;
        s8 done, pad29, loop;
        u8 pad2B[0x34 - 0x2B];
        s32 time;
        u8 pad38[8];
        u8 state[0xC];
    } clip;
    u8 timer[0x20];
    Handler *handler;
    u8 third[0x7E0 - 0x5E8];
    f32 delay, elapsed;
    u8 pad7E8[0x980 - 0x7E8];
    s128 position, previous;
};

extern "C" {
extern const Name D_006D2730;
extern s8 D_00733560, D_00733568;
extern Handler D_00733570, D_00733578;
extern u8 enemy_Camera_DamageDestructionContinuation_vtable[], enemy_Camera_DamageFlashContinuation_vtable[];
s32 enemy_ActionMachine_dispatch(void *, s32);
s32 sound_playAt(const Name *, s128, s32, s32, s32, s32, s32, f32);
void enemy_Flash_begin(void *, f32);
void enemy_Move_begin(void *, f32, f32, f32);
}

static inline s128 point(s128 value)
{
    /* matching device: hold 1.0f in t7. Only the low pair of the rotation is used. */
    register s32 w asm("t7") = 0x3F800000;
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(w, value));
    return m2c_ee_pcpyld(zw, value);
}

static inline s32 clipId(Model *model, s32 n)
{
    return n < model->count ? model->clips->third : 0;
}

/* Starts the hit sound, animation and half-second flash, adding movement and an encounter callback only if health
 * remains. */
extern "C" s32 enemy_Camera_enterDamage(Self *self)
{
    if (!D_00733560) {
        D_00733570.ops = enemy_Camera_DamageFlashContinuation_vtable;
        D_00733560 = 1;
    }
    if (!D_00733568) {
        D_00733578.ops = enemy_Camera_DamageDestructionContinuation_vtable;
        D_00733568 = 1;
    }
    s128 position = self->body->position;
    Name name = D_006D2730;
    u8 *first = self->first;
    u8 *state = self->clip.state;
    sound_playAt(&name, position, 64, 64, 0, 0, 0, 1.0f);
    self->firstTime = 0;
    enemy_ActionMachine_dispatch(first, 1);
    self->clip.time = 0;
    enemy_ActionMachine_dispatch(state, 1);
    Self::Clip *clip = &self->clip;
    clip->id = clipId(self->model, 2);
    clip->frame = 0;
    clip->done = 0;
    clip->loop = 1;
    self->clip.time = 0;
    enemy_ActionMachine_dispatch(state, 3);
    if (self->delay <= 0.0f) {
        self->delay = 0.0f;
        self->elapsed = 0.0f;
        self->handler = 0;
        enemy_Flash_begin(self->timer, 0.5f);
        enemy_ActionMachine_dispatch(self->third, 3);
    } else {
        self->handler = &D_00733570;
        enemy_Flash_begin(self->timer, 0.5f);
        enemy_ActionMachine_dispatch(self->third, 3);
        self->fadeFlag = 0;
        self->fadeMode = 2;
        enemy_Move_begin(self->fade, 100.0f, 0.0f, 0.0f);
        self->fadeTime = 0.0f;
        self->fadeValue = 0.0f;
        self->fadeDone = 0;
        self->fadeRate = 0.05f;
        self->firstTime = 0;
        enemy_ActionMachine_dispatch(first, 3);
        self->previous = self->position = point(self->body->position);
    }
    return 0;
}
