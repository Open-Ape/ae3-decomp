#include "common.h"
#include "demo_disc.h"
#include "game/demos/StrDemoScene.h"

struct Name { u128 a, b; };
/* Partial layouts. Field names are placeholders. */
struct Stage { u8 pad[0x28]; void *field28; };

extern "C" {
extern f32 game_pictureTime;
extern Stage *renderContexts;
extern const Name D_006E6F10, D_006E6F30;
extern const char D_006E6F50[], D_006E6F58[];
void *startScene_create();
void ProcessList_begin(void *);
void ProcessList_end(void *);
void ProcessList_update(void *);
void ProcessList_draw(void *);
void ProcessList_interact(void *);
void ProcessList_step(void *);
void effects_setPaused(s32);
void *createStageScene(const Name &, s32);
void *MpegDemoScene_create(const Name &, s32, s32);
void *SecretScene_create(const char *);
s32 strDemo_isSkipPressed();
void screenFade_update();
void screenFade_toBlack(f32);
void realTimeDemo_update(f32);
void realTimeDemo_closeStream();
s32 realTimeDemo_isReady();
void realTimeDemo_start();
s32 realTimeDemo_isOver();
void Scene_update(void *);
void *getSceneManager();
void *SceneManager_getFirst(void *);
void SceneManager_draw(void *);
void shadow_draw(void *);
void *gallery_createScene(const Name &, bool);
void *MGSEndingScene_create();
void Octaword_fromText(Name *, const char *);
}

/* Runs one frame of the scene. State 0 waits for three frames, state 1 for the end of the movie or a button press,
 * and state 2 returns the scene chosen by next. Returns 0 to stay. */
extern "C" void *StrDemoScene_update(StrDemoScene *self)
{
    void *group = self->group;
    ProcessList_begin(group);
    ProcessList_update(group);
    ProcessList_draw(group);
    SceneManager_draw(getSceneManager());
    shadow_draw(renderContexts->field28);
    ProcessList_interact(group);
    ProcessList_step(group);
    screenFade_update();
    ProcessList_end(group);
    self->frames++;
    switch (self->state) {
    case 0:
        if (realTimeDemo_isReady() && self->frames >= 3) {
            realTimeDemo_start();
            effects_setPaused(0);
            self->state = 1;
            self->wait = 0;
        }
        break;
    case 1: {
        /* matching device: read the frame time before the counter; it decides their registers. */
        f32 step = game_pictureTime;
        self->wait++;
        realTimeDemo_update(step);
        Scene_update(SceneManager_getFirst(getSceneManager()));
        if (realTimeDemo_isOver() || (self->wait > 60 && strDemo_isSkipPressed())) {
            self->state = 2;
            if (strDemo_isSkipPressed())
                screenFade_toBlack(0.0001f);
            realTimeDemo_closeStream();
            return 0;
        }
        break;
    }
    /* matching device: an empty case gives retail's order of comparisons. */
    case 2:
        break;
    }
    if (self->state == 2) {
        if (isDemo())
            return SecretScene_create(D_006E6F50);
        switch (self->next) {
        default:
            return startScene_create();
        case 0:
            return MGSEndingScene_create();
        case 3: {
            Name n;
            Octaword_fromText(&n, D_006E6F58);
            return gallery_createScene(n, true);
        }
        case 2: {
            Name n = D_006E6F30;
            return createStageScene(n, 0);
        }
        case 1: {
            Name n = D_006E6F10;
            return MpegDemoScene_create(n, 0, 0);
        }
        }
    }
    return 0;
}
