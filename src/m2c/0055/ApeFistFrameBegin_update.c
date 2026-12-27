#include "common.h"

typedef struct {
    u128 a, b;
} Name;

void profiler_beginSection(void *, u32);
void collisionWorld_clear(void);
void *getSceneManager(void);
s32 SceneManager_find(void *, Name *);
void *SceneManager_getFirst(void *);
void Scene_preDraw(void *);

extern u8 D_007013F0[];
extern Name D_007013D0;

/* Runs first in the update pass of each picture: starts its time measurement, empties the collision world and prepares
 * the models for drawing. */
void ApeFistFrameBegin_update(void)
{
    Name name;
    profiler_beginSection(D_007013F0, 0x80000080);
    collisionWorld_clear();
    name = D_007013D0;
    if (SceneManager_find(getSceneManager(), &name)) {
        Scene_preDraw(SceneManager_getFirst(getSceneManager()));
    }
}
