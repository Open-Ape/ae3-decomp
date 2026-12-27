#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **getPlayer();
extern s128 D_006FB080; /* Takes the control away from the player. */
/* "player" */

void mgsMetal_holdPlayer(void) {
    Entity *player;
    PlayerPart *playerPart;

    player = getPlayer();
    if (player != NULL) {
        playerPart = player->vtable->query(player, D_006FB080);
        if (playerPart != NULL) {
            playerPart->vtable->hold(playerPart, 1, 0);
        }
    }
}
