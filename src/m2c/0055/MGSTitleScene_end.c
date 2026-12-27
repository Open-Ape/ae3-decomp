#include "common.h"
#include "game/mgs/MGSTitleScene.h"
void stickInputs_finish();
void ***getSceneManager(void);
void SceneManager_remove();
void spriteLayers_delete();
void mgsTasks_destroy();
typedef struct { s128 a, b; } Name;
extern Name D_00701310;

/* Removes menus, sprite layers and models of the title screen when it is left. */
s32 MGSTitleScene_end(MGSTitleScene *self) {
    Name tmp;
    mgsTasks_destroy((s32)self->object);
    spriteLayers_delete(0x21);
    spriteLayers_delete(0x1B);
    spriteLayers_delete(0x17);
    tmp = D_00701310;
    SceneManager_remove(getSceneManager(), &tmp);
    stickInputs_finish();
    return 2;
}
