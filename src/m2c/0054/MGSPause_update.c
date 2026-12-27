#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void mgsPauseBackground_open(s32);
void *getSceneManager(void);
void *SceneManager_find(void *, Name *);
void Scene_setHidden(void *, s32);
void mgsTasks_update(s32);

extern u8 D_00635548;
extern Name D_006FD900;

typedef struct {
    s32 state;
    s32 f4;
    s32 f8;
    s32 fC;
} Object;

/* Opens the pause when it was asked for, hides the scene of the stage, and runs the screens of the pause in each frame. */
void MGSPause_update(Object *self)
{
    if (D_00635548 == 0) {
        if (self->state == 1) {
            Name name;
            mgsPauseBackground_open(self->fC);
            name = D_006FD900;
            Scene_setHidden(SceneManager_find(getSceneManager(), &name), 1);
            self->state++;
        }
        mgsTasks_update(self->f8);
    }
}
