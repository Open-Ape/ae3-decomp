#include "common.h"
#include "game/entity/parts.h"

extern "C" int getPlayer();
extern "C" s128 D_0071CC60; /* Is the player running? Asked in every frame by a stone between two places, which counts how long he does. */
/* "player" */

extern "C" bool stone_isPlayerRunning()
{
    Entity *player = (Entity *)getPlayer();
    if (player) {
        PlayerPart *playerPart = (PlayerPart *)player->query(D_0071CC60);
        if (playerPart && (unsigned)(playerPart->action() - 21) < 2)
            return true;
    }
    return false;
}
