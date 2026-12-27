/* matching device: -Os -G0 -mno-check-zero-division retains the EE remainder operation. */
#include "common.h"
#include "m2c_macros.h"

void MGSMetalBody_cameraBehindPlayer();
void MGSMetalBody_shakeRandomly(void *, s32, f32);
s32 MGSMetalBody_chooseAttack();
M2C_UNK Octaword_fromText();
s32 sound_playAt(s128 *, s128, s32, s32, s32, s32, s32, f32);
u32 Random_next();
extern f32 game_pictureTime;
extern M2C_UNK gameRandom;
extern struct Names { void *v[3]; } D_006FB048;
extern M2C_UNK D_006FB058;

/* Drives the robot slowly to the player on its rail and chooses the next attack; at the end of the way the player is
 * killed. */
void MGSMetalBody_stateApproach(void *self)
{
    s128 name[2];
    struct Names names;
    f32 timer;
    u32 index;

    if (M2C_FIELD(self, s32 *, 0x294) == 0) {
        M2C_FIELD(self, s32 *, 0x294) = 1;
        Octaword_fromText(name, &D_006FB058);
        sound_playAt(name, M2C_FIELD(self, s128 *, 0), 0x40, 0x40, 0, 0, 0, 1.0f);
    }
    MGSMetalBody_shakeRandomly(self, 0x03030303, 0.3f);
    MGSMetalBody_cameraBehindPlayer(self);
    if (M2C_FIELD(self, f32 *, 0x234) <= 0.0f) {
        timer = M2C_FIELD(self, f32 *, 0x23C) + game_pictureTime;
        M2C_FIELD(self, f32 *, 0x23C) = timer;
        M2C_FIELD(self, f32 *, 0x224) = (f32) (M2C_FIELD(self, f32 *, 0x224) + 0.06f);
        if (timer >= 0.5f) {
            names = D_006FB048;
            index = (Random_next(&gameRandom) >> 16) % 3U;
            M2C_FIELD(self, f32 *, 0x23C) = (f32) (M2C_FIELD(self, f32 *, 0x23C) - 0.5f);
            Octaword_fromText(name, names.v[index]);
            sound_playAt(name, M2C_FIELD(self, s128 *, 0), 0x40, 0x40, 0, 0, 0, 1.0f);
        }
        if (M2C_FIELD(self, f32 *, 0x224) >= 100.0f) {
            M2C_FIELD(self, f32 *, 0x224) = 100.0f;
            M2C_FIELD(self, s32 *, 0x288) = 0x26;
            /* matching device: keep the owner live across the final timer reset. */
            __asm__("" : "+r"(self));
            M2C_FIELD(self, f32 *, 0x23C) = 0.0f;
            return;
        }
    }
    if (MGSMetalBody_chooseAttack(self) != 0) {
        M2C_FIELD(self, f32 *, 0x23C) = 0.0f;
        Octaword_fromText(name, &D_006FB058);
        sound_playAt(name, M2C_FIELD(self, s128 *, 0), 0x40, 0x40, 0, 0, 0, 1.0f);
        M2C_FIELD(self, s32 *, 0x294) = 0;
    }
}
