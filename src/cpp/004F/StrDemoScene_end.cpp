#include "common.h"
#include "game/demos/StrDemoScene.h"

struct Name { u128 a, b; };

extern "C" {
extern Name D_006E6EF0;
void realTimeDemo_delete(void *);
void music_endAll();
void screenFade_removeBars();
void sceneCollision_deleteAll();
void *getSceneManager();
void SceneManager_remove(void *, Name *);
void ProcessList_clear(void *);
void cameras_finalize();
void screenFade_hideBars();
void shadow_stop();
}

/* Ends the scene of a real-time demo: removes the demo, the music, the collision data and the processes. */
extern "C" s32 StrDemoScene_end(StrDemoScene *self)
{
    realTimeDemo_delete(self);
    music_endAll();
    screenFade_removeBars();
    if (self->active) {
        sceneCollision_deleteAll();
    }
    Name n = D_006E6EF0;
    SceneManager_remove(getSceneManager(), &n);
    ProcessList_clear(self->group);
    cameras_finalize();
    screenFade_hideBars();
    shadow_stop();
    return 2;
}
