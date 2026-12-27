#include "common.h"
#include "m2c_macros.h"
void PlayerBody_updateUntouchable(M2C_UNK **);
void PlayerBody_stopBlinking(void **);
extern f32 game_pictureRate;
extern s32 currentPlayer;

void PlayerBody_setUntouchable(void *owner, f32 duration) {
    s8 *base = owner;
    void *state;

    state = M2C_FIELD(M2C_FIELD(base, void **, 0x2E4), void **, 4);
    if (duration <= 0.0f) {
        M2C_FIELD(owner, s32 *, 0x830) = 0;
        PlayerBody_stopBlinking(owner);
        M2C_FIELD(state, s32 *, 0xC) = (s32) currentPlayer;
        return;
    }
    M2C_FIELD(state, s32 *, 0xC) = 0;
    base = state;
    M2C_FIELD(owner, s32 *, 0x830) = (s32) ((s32) (duration * game_pictureRate) + 1);
    M2C_FIELD(base, f32 *, 0x18) = 4.0f;
    M2C_FIELD(state, f32 *, 0x1C) = 2.0f;
    M2C_FIELD(state, f32 *, 0x14) = duration;
    PlayerBody_updateUntouchable(owner);
}
