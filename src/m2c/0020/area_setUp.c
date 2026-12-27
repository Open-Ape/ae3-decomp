#include "common.h"
#include "m2c_macros.h"

M2C_UNK EffectPlacerEntity_create();
M2C_UNK effects_removeAllAndScreen();
M2C_UNK enemy_System_setUpArea();
s32 area_isSetupSkipHeld();
M2C_UNK area_createPlayerAtOrigin();
s32 area_runSetupScripts();
M2C_UNK createChipItemManager();
M2C_UNK chipItems_placeItems();
s32 stage_isSnakeGame();
s32 DebugCamera_create();
M2C_UNK stageIntro_clearRequests();
M2C_UNK cameras_add();
s32 gameMode_isTimeAttack();
M2C_UNK sceneCollision_enter();
M2C_UNK collisionWorld_clear();
M2C_UNK stageWalls_build();
M2C_UNK TrapSingleEntity_create();
extern s32 game_buildKind;
extern s32 stagePlaceholders;

/* Fills a freshly loaded area: collision, items, the objects of the area script, the player and the placer of effects. */
void area_setUp(void) {
    collisionWorld_clear();
    sceneCollision_enter();
    stageWalls_build();
    if (game_buildKind != 2) {
        cameras_add(DebugCamera_create());
    }
    effects_removeAllAndScreen();
    if (area_isSetupSkipHeld() != 0) {
        area_createPlayerAtOrigin();
        return;
    }
    if (stage_isSnakeGame() == 0) {
        createChipItemManager();
        if (gameMode_isTimeAttack() == 0) {
            chipItems_placeItems(stagePlaceholders);
        }
    }
    TrapSingleEntity_create();
    stageIntro_clearRequests();
    if (area_runSetupScripts() != 0) {
        enemy_System_setUpArea();
    } else {
        area_createPlayerAtOrigin();
    }
    EffectPlacerEntity_create();
}
