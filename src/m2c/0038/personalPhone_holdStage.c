#include "common.h"
#include "game/entity/parts.h"

void EntityKinds_constructFromFour(void *, s32, s32, s32, s32);
void entities_setRunningKinds(s32);

Entity *getPlayer(void);
extern u128 D_0071A2D0; /* Stops all objects of the stage except a few kinds and holds the player still while a phone call runs. */
/* "player" */

void personalPhone_holdStage(void)
{
    s32 handle[4];
    Entity *player;
    PlayerPart *playerPart;
    EntityKinds_constructFromFour(handle, 1, 2, 8, 0);
    entities_setRunningKinds(handle[0]);
    player = getPlayer();
    playerPart = player->vtable->query(player, D_0071A2D0);
    playerPart->vtable->hold(playerPart, 1, 0);
}
