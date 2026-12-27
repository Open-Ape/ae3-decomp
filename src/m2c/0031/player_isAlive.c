#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

s32 (***Camera_getActiveRequest(s32))(M2C_UNK);
void **getPlayer();
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
extern s128 D_00708A80; /* "player" */

s32 player_isAlive(void) {
    PlayerPart *playerPart;
    Entity *player;

    player = getPlayer();
    playerPart = player->vtable->query(player, D_00708A80);
    return playerPart->vtable->action(playerPart) != 0xF;
}
