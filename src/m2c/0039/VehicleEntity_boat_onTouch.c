#include "common.h"
#include "game/entity/parts.h"
#include "game/vehicles/VehicleEntity_boat.h"

void **getPlayer();
extern s128 D_0071E4E0; /* "main_player" */

void VehicleEntity_boat_onTouch(VehicleEntity_boat *self, s32 arg1) {
    Entity *player;
    MainPlayerPart *mainPlayer;

    if (self->active == 0) {
        player = getPlayer();
        if (player == arg1) {
            mainPlayer = player->vtable->query(player, D_0071E4E0);
            mainPlayer->vtable->ride(mainPlayer, 1, &self->unknown_9D0);
        }
    }
}
