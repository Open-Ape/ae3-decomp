#include "common.h"
#include "game/mgs/MGSCodecScene.h"
void textFiles_remove();
void ***getSceneManager(void);
void SceneManager_remove();
void spriteLayers_delete();
void mgsTasks_destroy();
typedef struct { s128 a, b; } Name;
extern Name D_006F9350;

/* Removes the texts, the codec screen, the sprite layers and the 3D scene when the radio call is over. */
s32 MGSCodecScene_end(MGSCodecScene *self) {
    Name tmp;
    tmp = *(Name *)&self->unknown_20;
    textFiles_remove(tmp);
    mgsTasks_destroy((s32)self->unknown_8);
    spriteLayers_delete(0x21);
    spriteLayers_delete(0x1B);
    tmp = D_006F9350;
    SceneManager_remove(getSceneManager(), &tmp);
    return 2;
}
