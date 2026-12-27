#include "common.h"
#include "game/minigames/ApeFistField.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Object { virtual void release(); virtual void destroy(); };
extern "C" {
extern Name D_00701480;
void stickInputs_finish();
void shadow_stop();
void effects_removeAll();
void ***getSceneManager();
void SceneManager_remove(s32 *, s32);
void collisionWorld_delete();

/* Called when the scene of Ape Fist ends: deletes the minigame, then the stick recognition, shadows, effects, model
 * scene and collision world. */
s32 ApeFistField_end(ApeFistField *self)
{
    if (self->target)
        ((Object *)self->target)->destroy();
    stickInputs_finish();
    shadow_stop();
    effects_removeAll();
    Name key(D_00701480);
    SceneManager_remove((s32 *)getSceneManager(), (s32)&key);
    collisionWorld_delete();
    return 1;
}
}
