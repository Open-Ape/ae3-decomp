#include "common.h"
#include "game/entity/parts.h"

extern "C" int getPlayer();
extern "C" s128 D_00718400; /* False only while the player rides a vehicle such as a car, tank or boat; wind and current ask it before each push
 * and then leave him alone. */
/* "player" */

extern "C" bool force_isPlayerNotRiding()
{
    Entity *player = (Entity *)getPlayer();
    if (player) {
        PlayerPart *playerPart = (PlayerPart *)player->query(D_00718400);
        if (playerPart && playerPart->action() == 0x29)
            return false;
    }
    return true;
}
