#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
void EntityKinds_constructFromFour();
void entities_setRunningKinds();
int getPlayer();
extern s128 D_0071D9E0; /* "stationDemoIF" */
extern s128 D_0071DAB0; /* "player" */

void StationTalk_start(void *arg0) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x10] __attribute__((aligned(16)));
    Entity *entity;
    Entity *player;
    PlayerPart *playerPart;
    StationDemoPart *talk;
    void *var_s0;

    var_s0 = arg0;
    EntityKinds_constructFromFour(sp, 1, 5, 0, 0);
    entities_setRunningKinds(M2C_FIELD(sp, s32 *, 0x0));
    player = (Entity *)getPlayer();
    playerPart = player->vtable->query(player, D_0071DAB0);
    playerPart->vtable->hold(playerPart, 1, 0);
    entity = M2C_FIELD(var_s0, Entity **, 4);
    talk = entity->vtable->query(entity, D_0071D9E0);
    if (talk != NULL) {
        talk->vtable->start(talk);
    }
}
