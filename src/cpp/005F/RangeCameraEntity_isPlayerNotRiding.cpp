#include "common.h"
#include "game/entity/parts.h"

extern "C" int getPlayer();
extern "C" s128 D_0071AEE0; /* False while the player sits in a vehicle; range cameras then do not enter their boxes, so they cannot take over the
 * view. */
/* "player" */

extern "C" bool RangeCameraEntity_isPlayerNotRiding(void *self)
{
    Entity *player = (Entity *)getPlayer();
    if (player) {
        PlayerPart *playerPart = (PlayerPart *)player->query(D_0071AEE0);
        if (playerPart && playerPart->action() == 0x29)
            return false;
    }
    return true;
}
