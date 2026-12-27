#include "common.h"

/* Engine start: plays two start sounds, then the idling loop, and after three seconds the eye flash and the drill loop.
   Field roles are inferred from the calls and from the neighbouring state handlers. */
struct Name { u128 lo, hi; };
struct Self {
    u128 position;
    u8 pad10[0x200];
    f32 angle, angleRate;
    u8 pad218[4];
    f32 blend, blendRate;
    u8 pad224[0x18];
    f32 timer;
    u8 pad240[0x48];
    s32 state;
    u8 pad28C[8];
    s32 count;
    u8 pad298[4];
    s32 loop;
};

extern "C" {
extern f32 game_pictureTime;
extern const char D_006FAF60[]; /* MGS_ms_enginestart01 */
extern const char D_006FAF78[]; /* MGS_ms_eyeflash */
extern const char D_006FAF88[]; /* MGS_ms_drill_sart_LP */
extern const char D_006FAFA0[]; /* MGS_ms_enginestart02 */
extern const char D_006FAFB8[]; /* MGS_ms_idoling_LP */
void MGSMetalBody_cameraBehindPlayer(Self *);
void MGSMetalBody_shakeRandomly(Self *, s32, f32);
void Octaword_fromText(Name *, const char *);
s32 sound_playAt(const Name *, u128, s32, s32, s32, s32, s32, f32);

/* Starts the engine for three seconds with sounds, then lights the eyes and lets the drills turn. */
void MGSMetalBody_stateStartEngine(Self *self)
{
    self->timer += game_pictureTime;
    MGSMetalBody_cameraBehindPlayer(self);
    MGSMetalBody_shakeRandomly(self, 0x01010001, 0.5f);

    s32 count = ++self->count;
    if (count == 30 || count == 60) {
        Name name;
        Octaword_fromText(&name, D_006FAF60);
        sound_playAt(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
    } else if (count == 90) {
        Name name;
        Octaword_fromText(&name, D_006FAFA0);
        sound_playAt(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
        Octaword_fromText(&name, D_006FAFB8);
        sound_playAt(&name, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
    }

    if (self->timer > 3.0f) {
        f32 zero = 0.0f;
        self->blend = zero;
        self->angle = 0.34906581f;
        self->angleRate = 0.001f;
        self->blendRate = 0.05f;

        Name flash;
        Octaword_fromText(&flash, D_006FAF78);
        sound_playAt(&flash, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
        Name drill;
        Octaword_fromText(&drill, D_006FAF88);
        self->loop = sound_playAt(&drill, self->position, 0x40, 0x40, 0, 0, 0, 1.0f);
        self->state = 3;
        self->timer = zero;
        self->count = 0;
    }
}
}
