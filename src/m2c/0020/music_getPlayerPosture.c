#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **getPlayer();
extern s128 D_006DE070; /* Posture of the player: 0 standing or no player, 1 low, 2 hiding; the music becomes softer for 1 and 2. */
/* "main_player" */

s32 music_getPlayerPosture(void) {
    Entity *player;
    MainPlayerPart *mainPlayer;

    player = getPlayer();
    if (player == NULL) return 0;
    mainPlayer = player->vtable->query(player, D_006DE070);
    if (mainPlayer == NULL) return 0;
    return mainPlayer->vtable->virtual_04(mainPlayer);
}
