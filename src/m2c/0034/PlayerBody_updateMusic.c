#include "common.h"
#include "m2c_macros.h"

void music_loadCostume(s32);
void music_duckForCostume(void);
void music_endCostume(void);
void music_startCostume(void);
void music_endGenieDance(void);
void music_startGenieDance(void);
void music_pauseGenieDance(void);
void music_resumeGenieDance(void);
s32 PlayerBody_hasMusic(s32, s32);
s32 SpuCache_isIdle(void **);
_Bool SoundBdLoader_isGroupDone(void *, const char *);

extern void **D_006981D0;
extern void *D_006981D8;
extern const char D_007116A8[];

void PlayerBody_updateMusic(void *self)
{
    u32 state;
    s32 request;
    s32 apply;
    s32 target;

    request = M2C_FIELD(self, s32 *, 0x414);
    if (!request)
        return;

    apply = 0;
    if (((u32)request - 2) < 3U) {
        state = M2C_FIELD(self, s32 *, 0x410);

        if (state != 0xB) {
            if (state == 2) {
                if (SpuCache_isIdle(D_006981D0) != 0) {
                    music_duckForCostume();
                    target = 9;
                    goto set_state;
                }
            } else if (state == 9) {
                u32 range = (u32)request - 3;

                if (range < 2U) {
                    target = 3;
                    /* matching device: keep the assignment in the branch delay slot. */
                    __asm__("");
                    goto set_state;
                }
            } else if (state == 3) {
                if (SoundBdLoader_isGroupDone(D_006981D8, D_007116A8) != 0) {
                    music_loadCostume(M2C_FIELD(self, s32 *, 0x418));
                    target = 0xA;
set_state:
                    M2C_FIELD(self, s32 *, 0x410) = target;
                }
            } else if (state == 0xA) {
                if (request == 4) {
                    M2C_FIELD(self, s32 *, 0x410) = request;
                }
            } else if (state == 4) {
                if (SoundBdLoader_isGroupDone(D_006981D8, D_007116A8) != 0) {
                    music_startCostume();
                    M2C_FIELD(self, s32 *, 0x410) = 0xB;
                }
            } else if (PlayerBody_hasMusic((s32)self, M2C_FIELD(self, s32 *, 0x418)) != 0) {
                M2C_FIELD(self, s32 *, 0x410) = 2;
            }
        }
    } else if (M2C_FIELD(self, s32 *, 0x410) != request) {
        if (request == 1) {
            apply = 1;
            music_endCostume();
        } else if (request == 5) {
            apply = 1;
            music_endGenieDance();
        } else if (request == 6) {
            apply = 1;
            music_startGenieDance();
        } else if (request == 7) {
            apply = 1;
            music_pauseGenieDance();
        } else if (request == 8) {
            apply = 1;
            music_resumeGenieDance();
        }
    }
    if (apply != 0) {
        s32 next = M2C_FIELD(self, s32 *, 0x414);
        M2C_FIELD(self, s32 *, 0x414) = 0;
        M2C_FIELD(self, s32 *, 0x410) = next;
    }
}
