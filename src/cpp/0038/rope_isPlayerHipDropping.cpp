#include "common.h"
#include "game/entity/parts.h"

extern "C" int getPlayer();
extern "C" s128 D_0071C140; /* Whether the player comes down in a hip drop; if so when a rope is touched, the rope bends down twice as far. */
/* "player" */

extern "C" bool rope_isPlayerHipDropping()
{
    Entity *player = (Entity *)getPlayer();
    if (player) {
        PlayerPart *playerPart = (PlayerPart *)player->query(D_0071C140);
        if (playerPart && playerPart->action() == 0x23)
            return true;
    }
    return false;
}
