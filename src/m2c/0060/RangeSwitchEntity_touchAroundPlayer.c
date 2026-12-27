#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **getPlayer();
extern s128 D_0071BC20; /* Lets the player touch all objects near him once more while the trigger is on, if the object is set to do that. */
/* "main_player" */

void RangeSwitchEntity_touchAroundPlayer(void *arg0) {
    Entity *player;
    MainPlayerPart *mainPlayer;

    if (M2C_FIELD(arg0, u8 *, 0x4F2) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x5F4) != 0) {
            player = getPlayer();
            if (player != NULL) {
                mainPlayer = player->vtable->query(player, D_0071BC20);
                if (mainPlayer != NULL) {
                    mainPlayer->vtable->touchAround(mainPlayer);
                }
            }
        }
    }
}
