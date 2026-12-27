#include "common.h"
#include "game/mgs/MGSCodecScene.h"

s32 mgsCodec_startCall(MGSCodecScene *);
void mgsTasks_update(void *);
void *getSceneManager(void);
void SceneManager_draw(void *);
void spriteLayers_draw(void);
s32 mgsCodecScreen_isFinished(void);
void mgsCodecScreen_endCall(void);
s32 MGSCodecScene_createNextScene(MGSCodecScene *);

/* Step the state machine, then run the per-frame updates. */
s32 MGSCodecScene_update(MGSCodecScene *self) {
    if (self->state == 0) {
        self->state = 1;
    } else if (self->state == 1) {
        if (mgsCodec_startCall(self)) return MGSCodecScene_createNextScene(self);
        self->state++;
    } else if (self->state == 2) {
        if (mgsCodecScreen_isFinished()) {
            mgsCodecScreen_endCall();
            return MGSCodecScene_createNextScene(self);
        }
    }
    mgsTasks_update(self->unknown_8);
    SceneManager_draw(getSceneManager());
    spriteLayers_draw();
    return 0;
}
