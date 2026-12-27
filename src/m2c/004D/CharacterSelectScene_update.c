#include "common.h"
#include "m2c_macros.h"

void IdleTimer_update(s32);
void ** createStageStartScene();
void *** getSceneManager();
void SceneManager_draw();
void shadow_draw();
void spriteLayers_draw();
void collisionWorld_clear();
void stageWalls_build();
void StepRunner_run(void *);
extern M2C_UNK D_006477F0;
extern void *renderContexts;
typedef struct { s128 a, b; } Name;
extern const Name D_006DE620;
extern u8 D_0073B244;

/* Runs the present step and draws the scene each frame; after the choice it returns the next scene, the start of stage
 * zero_a, otherwise 0. */
s32 CharacterSelectScene_update(s32 arg0) {
    Name key;
    s32 var_v0;

    collisionWorld_clear();
    stageWalls_build();
    StepRunner_run(&D_006477F0);
    spriteLayers_draw();
    SceneManager_draw(getSceneManager());
    shadow_draw(M2C_FIELD(renderContexts, s32 *, 0x28));
    if (D_0073B244 != 0) {
        key = D_006DE620;
        var_v0 = (s32)createStageStartScene(&key, 0);
    } else {
        IdleTimer_update(arg0 + 8);
        var_v0 = 0;
    }
    return var_v0;
}
