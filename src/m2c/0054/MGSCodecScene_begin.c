#include "common.h"
#include "m2c_macros.h"
#include "game/mgs/MGSCodecScene.h"

void textFiles_add();
void stageFiles_loadDirectory();
void screenFade_toBlack(f32);
void Scene_addDefaultLights();
void *** getSceneManager();
void *SceneManager_create();
s32 SceneManager_getFirst();
_Bool spriteLayers_create();
void *mgsTasks_create();
u8 *mgsCodecScreen_create();
void Octaword_fromText();
void MemoryManager_pushGroup();
typedef struct { s128 a, b; } Name;
extern const Name D_006F92D0;
extern const Name D_006F92F0;
extern M2C_UNK D_006F9310;
extern M2C_UNK D_006F9320;
extern M2C_UNK D_006F9338;

/* Loads the files and texts of the radio call, makes the 3D scene for the faces and the codec screen, and starts with
 * a black picture. */
void MGSCodecScene_begin(MGSCodecScene *self) {
    Name name;
    void *temp_v0;

    MemoryManager_pushGroup(&D_006F9310);
    stageFiles_loadDirectory(&D_006F9320);
    Octaword_fromText(&name, &D_006F9338);
    s128 second = name.b;
    s128 first = name.a;
    self->unknown_20 = first;
    /* matching device: load the pair into separate registers. */
    __asm__("" : "+r"(first), "+r"(second));
    self->unknown_30 = second;
    textFiles_add(&name, 0, 0);
    name = D_006F92D0;
    SceneManager_create(getSceneManager(), &name);
    Scene_addDefaultLights(SceneManager_getFirst(getSceneManager()));
    screenFade_toBlack(0.0f);
    self->state = 0;
    spriteLayers_create(0x21, 8, 0x40);
    spriteLayers_create(0x1B, 0x10, 0x30);
    temp_v0 = mgsTasks_create();
    self->unknown_8 = temp_v0;
    name = D_006F92F0;
    self->unknown_C = mgsCodecScreen_create(temp_v0, &name, 1);
}
