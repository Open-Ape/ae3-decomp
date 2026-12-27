#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **getPlayer();
extern s128 D_0071C970; /* Ends the state in which the player is held by an object of the stage. */
/* "player" */

void snapPlayer_release(void) {
    Entity *player;
    PlayerPart *playerPart;

    player = getPlayer();
    if (player != NULL) {
        playerPart = player->vtable->query(player, D_0071C970);
        if (playerPart != NULL) {
            playerPart->vtable->hold(playerPart, 0, 0);
        }
    }
}
