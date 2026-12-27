#include "common.h"
#include "m2c_macros.h"

void MGSMetalBody_cameraBehindPlayer();
M2C_UNK MGSMetalBody_shakeRandomly(void *, s32, f32);
typedef struct { s128 lo, hi; } Name;
Name Octaword_fromText(const char *);
M2C_UNK sound_playAt(Name *, s128, int, int, int, int, int, f32);
extern f32 game_pictureTime;
extern M2C_UNK D_006FAFE8;

/* Lets the robot stand trembling for ten seconds before it starts to move. */
void MGSMetalBody_stateBoot(void *arg0) {
    Name name;
    s32 temp_t6;

    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) (M2C_FIELD(arg0, f32 *, 0x23C) + game_pictureTime);
    MGSMetalBody_shakeRandomly(arg0, 0x07070707, 0.1f);
    MGSMetalBody_cameraBehindPlayer(arg0);
    temp_t6 = M2C_FIELD(arg0, s32 *, 0x294);
    M2C_FIELD(arg0, s32 *, 0x294) = (s32) (temp_t6 + 1);
    if ((temp_t6 % 120) == 0) {
        name = Octaword_fromText((const char *)&D_006FAFE8);
        sound_playAt(&name, M2C_FIELD(arg0, s128 *, 0), 0x40, 0x40, 0, 0, 0, 1.0f);
    }
    if (M2C_FIELD(arg0, f32 *, 0x23C) > 10.0f) {
        M2C_FIELD(arg0, s32 *, 0x294) = 0;
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
        M2C_FIELD(arg0, s32 *, 0x288) = 4;
    }
}
