#include "common.h"
#include "m2c_macros.h"
#include "game/minigames/ApeThrowField.h"

void * _Znwj(u32);
void ProcessList_add();
void effects_setPaused();
void effects_removeAllAndScreen();
void ** effectStep_get();
void SceneCamera_setAngle(s32, f32);
void stageFiles_loadDirectory();
void * stageFiles_getDirectory();
void stageFiles_endPreload();
void scene_loadFiles();
void ** collisionStep_get();
void stickInputs_initialize();
void *** getSceneManager();
void SceneManager_create();
void shadow_start();
void collisionWorld_create();
void Octaword_fromText();
void stageSounds_loadForArea();
void MemoryManager_pushGroup();
void ApeThrow_construct();
extern s32 D_0064943C;
typedef struct { s128 a, b; } Name;
extern const Name D_00702DD0;
extern M2C_UNK D_00702DF0;
extern M2C_UNK D_00702E00;
extern M2C_UNK D_00702E10;

/* Called when the scene of Ape Throw starts: loads its files, sets up collision, shadows and the parts of each
 * picture, and creates the minigame itself. */
void ApeThrowField_begin(ApeThrowField *self) {
    u8 sp[0x20] __attribute__((aligned(16)));
    M2C_UNK **temp_v0;
    void *temp_s0;

    s32 handle = D_0064943C;
    temp_s0 = (u8 *)self + 0x8;
    SceneCamera_setAngle(handle, 60.0f);
    Octaword_fromText(sp, &D_00702DF0);
    stageSounds_loadForArea(sp);
    MemoryManager_pushGroup(&D_00702E00);
    stageFiles_endPreload();
    stageFiles_loadDirectory(&D_00702E10);
    collisionWorld_create(0);
    *(Name *)sp = D_00702DD0;
    SceneManager_create(getSceneManager(), sp);
    scene_loadFiles(stageFiles_getDirectory());
    shadow_start(0);
    ProcessList_add(temp_s0, &self->unknown_C);
    ProcessList_add(temp_s0, collisionStep_get());
    ProcessList_add(temp_s0, &self->unknown_10);
    ProcessList_add(temp_s0, effectStep_get());
    ProcessList_add(temp_s0, &self->unknown_14);
    effects_removeAllAndScreen();
    effects_setPaused(0);
    stickInputs_initialize();
    temp_v0 = _Znwj(0x2F0);
    ApeThrow_construct(temp_v0);
    self->target = temp_v0;
}
