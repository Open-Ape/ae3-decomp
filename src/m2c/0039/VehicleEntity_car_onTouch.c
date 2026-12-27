#include "common.h"
#include "game/entity/parts.h"
#include "game/vehicles/VehicleEntity_car.h"

void **getPlayer();
extern s128 D_0071E8A0; /* "main_player" */

void VehicleEntity_car_onTouch(VehicleEntity_car *self, s32 arg1) {
    Entity *player;
    MainPlayerPart *mainPlayer;

    if (self->player == 0) {
        player = getPlayer();
        if (player == arg1) {
            mainPlayer = player->vtable->query(player, D_0071E8A0);
            mainPlayer->vtable->ride(mainPlayer, 1, &self->drawTransform);
        }
    }
}
