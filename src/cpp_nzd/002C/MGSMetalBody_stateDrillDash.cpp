/* matching device: -mno-check-zero-division retains the EE remainder operation. */
#include "common.h"

/* Braking run: the speed ramps up to 12.5, a random engine sound plays every quarter second, and the progress grows
   until it reaches 100. Field roles are inferred from this handler and its neighbours. */
typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    u128 xy, zw;
    /* matching device: pack each pair of scalar components in a general register. */
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xy);
}

struct Name { u128 lo, hi; };
struct SoundList { const char *names[3]; };
struct Self {
    u128 position;
    u8 pad10[0x200];
    f32 angle, angleRate;
    u8 pad218[0xC];
    f32 progress;
    union { f32 speed; s32 speedBits; };
    u8 pad22C[8];
    f32 delay;
    u8 pad238[4];
    f32 timer;
    u8 pad240[0x44];
    s32 flags, state;
    u8 pad28C[8];
    s32 count;
    f32 soundTimer;
    s32 loop;
};

extern "C" {
extern f32 game_pictureTime;
extern u8 gameRandom[];
extern const char D_006FAF88[]; /* MGS_ms_drill_sart_LP */
extern const char D_006FB188[]; /* MGS_ms_brake */
extern const SoundList D_006FB178;
void MGSMetalBody_cameraLevel(Self *);
void MGSMetalBody_shakeRandomly(Self *, s32, f32);
void MGSMetalBody_pushCorners(Self *, u128, f32);
void Octaword_fromText(Name *, const char *);
void sound_stop(s32, s32);
s32 sound_playAt(const Name *, u128, s32, s32, s32, s32, s32, f32);
u32 Random_next(void *);

/* Dashes with the drills up to 12.5 percent past its old place, or until a strong hit stops it, then brakes and stays
 * there; at 100 percent the player is killed. */
void MGSMetalBody_stateDrillDash(Self *self)
{
    MGSMetalBody_shakeRandomly(self, 0x00010010, 0.8f);
    MGSMetalBody_cameraLevel(self);

    s32 full = 0;
    self->flags |= 1;
    self->timer += 1.0f;
    self->speed += (self->timer * 0.0625f <? 1.0f) * 1.5f;
    if (self->speed > 12.5f) {
        self->speed = 12.5f;
        full = 1;
    }

    self->soundTimer += game_pictureTime;
    if (self->soundTimer >= 0.25f) {
        SoundList list = D_006FB178;
        u32 index = (Random_next(gameRandom) >> 16) % 3;
        self->soundTimer -= 0.25f;
        Name name;
        Octaword_fromText(&name, list.names[index]);
        sound_playAt(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
    }

    if (full || self->delay > 0.0f || self->progress + self->speed >= 100.0f) {
        self->progress += self->speed;
        if (self->progress >= 100.0f) {
            self->progress = 100.0f;
            self->state = 0x26;
            self->timer = 0.0f;
        } else {
            /* matching device: clear the speed as a word so that both lanes below read it back. */
            self->speedBits = 0;
            self->timer = 0.0f;
            self->count = 0;
            self->state = 4;
            MGSMetalBody_pushCorners(self, MakeVec4(self->speed, self->speed, -60.0f, 1.0f), 6.0f);
            self->angle = 0.34906581f;
            self->angleRate = 0.01f;
            sound_stop(self->loop, 1);
            /* matching device: reserve the first name slot of the frame. */
            Name reserved;
            Name name;
            Octaword_fromText(&name, D_006FAF88);
            self->loop = sound_playAt(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
            Octaword_fromText(&name, D_006FB188);
            sound_playAt(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
        }
    } else {
        self->speed -= 0.04f;
    }
}
}
