#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **getPlayer();
extern s128 D_0071C970; /* Puts the player into the state in which an object of the stage holds him; the argument goes on to the player's state. */
/* "player" */

void snapPlayer_hold(s32 arg0) {
    Entity *player;
    PlayerPart *playerPart;

    player = getPlayer();
    if (player != NULL) {
        playerPart = player->vtable->query(player, D_0071C970);
        if (playerPart != NULL) {
            playerPart->vtable->hold(playerPart, 1, arg0);
        }
    }
}
