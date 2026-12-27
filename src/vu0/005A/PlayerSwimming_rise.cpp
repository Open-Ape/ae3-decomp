#include "common.h"
#include "m2c_ee_packed.h"
#include "voice_line.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector builtins. */
namespace {
/* Layout inferred from the rise speed, the overhead probe and the surface test. */
typedef float Vec __attribute__((vector_size(16)));
struct Actor {
    u8 pad[0x20];
    s128 position;
    u8 pad30[0x20];
    f32 dx, dy;
    u8 pad58[4];
    f32 y, y1, y2;
    u8 pad68[0x1D8];
    f32 speedX, speedY;
    u8 pad248[4];
    f32 height, height1, height2;
    u8 pad258[0x344 - 0x258];
    f32 surface;
    u8 pad348[0x88];
    u8 sound[0x90];
    f32 scale;
};
struct State { s32 (*handler)(); s32 adjustment; };
enum SwimClip { CLIP_DASH = 5 };
struct Action {
    u8 pad[0x20];
    Actor *actor;
    u8 gap[12];
    State next;
    u8 pad38[6];
    u8 still, turning;
    bool dashing;
    u8 pad41[3];
    s32 stroke, splashDelay;
    u8 pad4C[0x6C];
    SwimClip clip;
};
struct Hit {
    Vec point, normal;
    s32 fields[3];
    bool hit;
};

/* matching device: pextlw replaces the Y lane in a general register. */
static inline Vec WithY(s128 v, f32 y)
{
    s128 lo;
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return (Vec)m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), lo);
}

/* matching device: pack the words in general registers. */
static inline Vec Up(f32 y)
{
    return (Vec)m2c_ee_vec4_bits(0.0f, y, 0.0f, 0.0f);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}
}

extern "C" {
extern f32 game_pictureRate;
extern const State D_0070F6E8, PlayerSwimming_Step_BeginShootNet;
extern const char D_0070F850[], D_0070F868[];
void PlayerSwimming_move(Action *, f32);
s32 PlayerSwimming_checkDash(Action *);
void LineHit_constructThick(Hit *, Vec, Vec, s32, s32, u8, f32);
void PlayerEffects_playSmallSplash(void *);
void PlayerEffects_playSound(void *, const char *);
s32 PlayerBody_hasInput(Actor *, s32);
s32 PlayerState_updateAll(Action *);
void PlayerEffects_say(void *, s32);
void PlayerSwimming_updateMotion(Action *);
s32 PlayerSwimming_updateAir(Action *);

static inline s32 Enter(Action *self, const State &state)
{
    __builtin_memcpy(&self->next, &state, sizeof(State));
    return PlayerState_updateAll(self);
}

/* Holds the actor at the swimming depth once it has floated up to it. */
static inline void FloatAtSurface(Action *self)
{
    Actor *actor = self->actor;
    f32 y = actor->surface - 6.0f;
    if (y - 0.5f <= actor->y && actor->height >= 0.0f) {
        actor->y1 = actor->y2 = actor->y = y;
        actor->dx = actor->dy = 0.0f;
        actor->height1 = actor->height2 = actor->height = 0.0f;
        actor->speedX = actor->speedY = 0.0f;
        self->still = PlayerBody_hasInput(actor, 2) ^ 1;
    } else {
        self->still = 0;
    }
}

/* Rises under water until the actor reaches the surface or something overhead. */
s32 PlayerSwimming_rise(Action *self)
{
    Hit hit;
    Actor *actor = self->actor;
    PlayerSwimming_move(self, 90.0f);
    PlayerSwimming_checkDash(self);
    f32 height = actor->height;
    height += self->dashing ? 3.0f : 1.2f;
    Vec start = Add(WithY(actor->position, actor->y), Up(5.0f));
    Vec end = Add(start, Up(height * actor->scale + 12.0f));
    LineHit_constructThick(&hit, start, end, 0, 0, 0, 2.0f);
    if (hit.hit)
        height = 0.0f;
    actor->height1 = actor->height2 = actor->height = height;
    actor->speedX = actor->speedY = 0.0f;
    if (actor->surface - 6.0f - actor->y < 1.0f) {
        if (self->dashing) {
            PlayerEffects_playSmallSplash(self->actor->sound);
            self->dashing = false;
            self->splashDelay = (s32)(game_pictureRate * 20.499998f * 0.016666666f);
        }
        self->clip = CLIP_DASH;
        void *sound = actor->sound;
        PlayerEffects_playSound(sound, D_0070F850);
        self->turning = 0;
        self->stroke = 0;
        if (PlayerBody_hasInput(actor, 4)) {
            return Enter(self, PlayerSwimming_Step_BeginShootNet);
        } else {
            PlayerEffects_say(sound, VOICE_LINE(41));
            PlayerEffects_playSound(sound, D_0070F868);
            return Enter(self, D_0070F6E8);
        }
    }
    FloatAtSurface(self);
    PlayerSwimming_updateMotion(self);
    return PlayerSwimming_updateAir(self);
}
}
