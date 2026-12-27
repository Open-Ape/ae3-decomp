#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

M2C_UNK entities_setRunningKinds();
void **getPlayer();
extern s128 D_0071D9E0; /* "stationDemoIF" */
extern s128 D_0071DAB0; /* "player" */

s32 StationTalk_update(void *arg0) {
    StationDemoPart *talk;
    s32 var_s0;
    s32 var_v0;
    Entity *entity;
    Entity *player;
    PlayerPart *playerPart;

    entity = M2C_FIELD(arg0, Entity **, 4);
    var_s0 = 1;
    talk = entity->vtable->query(entity, D_0071D9E0);
    if (talk != NULL) {
        var_s0 = talk->vtable->isDone(talk) == 0;
    }
    var_v0 = 1;
    if (var_s0 == 0) {
        entities_setRunningKinds(-1);
        player = getPlayer();
        playerPart = player->vtable->query(player, D_0071DAB0);
        playerPart->vtable->hold(playerPart, 0, 0);
        var_v0 = 0;
    }
    return var_v0;
}
