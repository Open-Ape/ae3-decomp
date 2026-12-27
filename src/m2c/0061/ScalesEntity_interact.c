#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **getPlayer();
extern s128 D_0071C8D0; /* "main_player" */

void ScalesEntity_interact(void) {
    Entity *player;
    MainPlayerPart *mainPlayer;

    player = getPlayer();
    if (player != NULL) {
        mainPlayer = player->vtable->query(player, D_0071C8D0);
        if (mainPlayer != NULL) {
            mainPlayer->vtable->touchAround(mainPlayer);
        }
    }
}
