#include "common.h"
#include "game/minigames/ApeThrowField.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Object { virtual void release(); virtual void destroy(); };
extern "C" {
extern Name D_00702E30;
void stickInputs_finish();
void shadow_stop();
void effects_removeAll();
void sceneCollision_deleteAll();
void ***getSceneManager();
void SceneManager_remove(s32 *, s32);
void collisionWorld_delete();

/* Called when the scene of Ape Throw ends: deletes the minigame, shadows, collision and scene, in the reverse order of
 * the start. */
s32 ApeThrowField_end(ApeThrowField *self)
{
    if (self->target)
        ((Object *)self->target)->destroy();
    stickInputs_finish();
    shadow_stop();
    effects_removeAll();
    sceneCollision_deleteAll();
    Name key(D_00702E30);
    SceneManager_remove((s32 *)getSceneManager(), (s32)&key);
    collisionWorld_delete();
    return 1;
}
}
