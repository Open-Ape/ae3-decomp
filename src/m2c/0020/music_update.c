#include "common.h"
#include "m2c_macros.h"

f32 music_stepTowards(f32, f32, f32);
void bgm_setVolume(void *, f32);
void bgm_setMuted(s32, u8);
s32 SpuCache_isIdle(void **);
s32 MusicState_updateSneakVolume(void *);
extern f32 game_pictureTime;
extern void *D_006477E8;
extern void **D_006981D0;

/* Continues volume fades of area, costume and dance music every frame; after the costume of the magician, probably
 * keeps the area's music silent until its sounds are loaded again. */
void music_update(void)
{
    void *state;
    f32 volume;
    f32 scaled;
    s32 mode = M2C_FIELD(D_006477E8, s32 *, 4);

    if (mode == 8) {
        if (SpuCache_isIdle(D_006981D0)) {
            bgm_setMuted(M2C_FIELD(D_006477E8, s32 *, 0x30), 0);
            M2C_FIELD(D_006477E8, s32 *, 4) = 1;
            return;
        }
        bgm_setMuted(M2C_FIELD(D_006477E8, s32 *, 0x30), 1);
        return;
    }
    if (mode == 6) {
        M2C_FIELD(D_006477E8, f32 *, 0x44) += game_pictureTime;
    } else {
        M2C_FIELD(D_006477E8, f32 *, 0x44) = 0.0f;
    }
    MusicState_updateSneakVolume(D_006477E8);
    state = D_006477E8;
    volume = music_stepTowards(M2C_FIELD(state, f32 *, 0x4C),
                          M2C_FIELD(state, f32 *, 0x50), M2C_FIELD(state, f32 *, 0x54));
    M2C_FIELD(state, f32 *, 0x4C) = volume;
    /* matching device: keep the scale load in f20 and multiply with f0 first. */
    scaled = M2C_FIELD(state, f32 *, 0x5C);
    scaled = volume * M2C_FIELD(state, f32 *, 0x5C);
    bgm_setVolume(M2C_FIELD(state, void **, 0x30), scaled);
    bgm_setVolume(M2C_FIELD(state, void **, 0x38), scaled);
    bgm_setVolume(M2C_FIELD(state, void **, 0x40), scaled);
}
