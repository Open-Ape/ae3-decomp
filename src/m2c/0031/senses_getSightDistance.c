#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **getPlayer();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
f32 memory_getSightDistance();
extern s128 D_00708250; /* "player" */

f32 senses_getSightDistance(s32 *arg0) {
    Entity *player;
    PlayerPart *playerPart;

    player = getPlayer();
    playerPart = player->vtable->query(player, D_00708250);
    return memory_getSightDistance(*arg0, playerPart->vtable->actionGroup(playerPart));
}
