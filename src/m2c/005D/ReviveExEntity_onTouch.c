#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

M2C_UNK IfcReviveEx_reachBox();
s32 entity_existsAndIsPlayer();
extern s128 D_00718280; /* "IfcReviveEx" */

void ReviveExEntity_onTouch(void **arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (entity_existsAndIsPlayer(arg1) != 0) {
        IfcReviveEx_reachBox(((Entity *)arg0)->vtable->query((Entity *)arg0, D_00718280), arg3);
    }
}
