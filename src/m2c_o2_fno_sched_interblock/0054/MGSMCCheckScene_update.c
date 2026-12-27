/* matching device: -O2 -G0 -fno-sched-interblock for instruction scheduling and register allocation. */
#include "quadword_pair.h"
#include "m2c_macros.h"

void fontFiles_onPlayModeChosen(s32);
void *createStageSceneAt(void *, void *);
s32 **MpegDemoScene_createMgsLogo(void);
void stickInputs_update(void);
void spriteLayers_draw(void);
void mgsTasks_update(s32);
void mgsTitle_restorePlayStatus(void);
extern const QuadwordPair D_006F9870;
extern const QuadwordPair D_006F9890;

/* Runs the check once a frame; when it is decided, returns the Dolby logo film that comes before the mini game, or the
 * hub, as next scene. */
void *MGSMCCheckScene_update(void *arg0)
{
    QuadwordPair keys[2];
    s32 mode = M2C_FIELD(arg0, s32 *, 0x10);
    void *result;
    if (mode == 1) {
        result = MpegDemoScene_createMgsLogo();
    } else if (mode == 2) {
        mgsTitle_restorePlayStatus();
        fontFiles_onPlayModeChosen(3);
        keys[0] = D_006F9870;
        keys[1].words[0] = D_006F9890.words[0];
        keys[1].words[1] = D_006F9890.words[1];
        result = createStageSceneAt(&keys[1], &keys[0]);
    } else {
        stickInputs_update();
        mgsTasks_update(M2C_FIELD(arg0, s32 *, 8));
        spriteLayers_draw();
        result = NULL;
    }
    return result;
}
