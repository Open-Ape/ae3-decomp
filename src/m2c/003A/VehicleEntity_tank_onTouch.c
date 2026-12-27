#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

void **getPlayer();
extern s128 D_0071FA20; /* "main_player" */

void VehicleEntity_tank_onTouch(void *arg0, s32 arg1) {
    Entity *player;
    MainPlayerPart *mainPlayer;

    if (M2C_FIELD(arg0, u8 *, 0xA34) == 0) {
        player = getPlayer();
        if (M2C_FIELD(arg0, s32 *, 0xA38) == 1) {
            if (player == arg1) {
                mainPlayer = player->vtable->query(player, D_0071FA20);
                mainPlayer->vtable->ride(mainPlayer, 1, arg0 + 0x990);
            }
        }
    }
}
