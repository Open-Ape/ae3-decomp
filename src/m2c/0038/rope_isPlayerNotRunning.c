#include "common.h"
#include "game/entity/parts.h"

int getPlayer(void);
extern s128 D_0071C140; /* True unless the player is sneaking, starting to run or running; the rope plays its touch sound only when it is true. */
/* "player" */

s32 rope_isPlayerNotRunning(void)
{
    Entity *player = (Entity *)getPlayer();
    PlayerPart *playerPart;
    s32 result;
    if (player && (playerPart = player->vtable->query(player, D_0071C140))) {
        if (playerPart->vtable->action(playerPart) == 0x16 || playerPart->vtable->action(playerPart) == 0x15 ||
            (result = playerPart->vtable->action(playerPart), result == 0x11)) {
            result = 0;
        } else {
            result = 1;
        }
    } else {
        result = 1;
    }
    return result;
}
