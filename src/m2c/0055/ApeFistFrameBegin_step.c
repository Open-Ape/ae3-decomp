#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void profiler_beginSection(void *, u32);
void *getSceneManager(void);
s32 SceneManager_find(void *, Name *);
void *SceneManager_getFirst(void *);
void Scene_update(void *);

extern u8 D_00701420[];
extern Name D_00701400;

/* Runs first in the step pass of each picture: starts its time measurement and updates the models of the scene. */
void ApeFistFrameBegin_step(void)
{
    Name name;
    profiler_beginSection(D_00701420, 0x80000080);
    name = D_00701400;
    if (SceneManager_find(getSceneManager(), &name)) {
        Scene_update(SceneManager_getFirst(getSceneManager()));
    }
}
