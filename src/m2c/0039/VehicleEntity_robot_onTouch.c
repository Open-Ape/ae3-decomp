#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"
#include "game/vehicles/VehicleEntity_robot.h"

void **getPlayer();
extern s128 D_0071F2C0; /* "main_player" */
extern M2C_UNK (*D_0072C690)(u8, s32, u8);

/* Called when something touches the robot: the player may get in if nobody drives it. */
void VehicleEntity_robot_onTouch(VehicleEntity_robot *self, s32 arg1) {
    Entity *player;
    MainPlayerPart *mainPlayer;

    if (self->active == 0) {
        player = getPlayer();
        if (player == arg1) {
            mainPlayer = player->vtable->query(player, D_0071F2C0);
            mainPlayer->vtable->ride(mainPlayer, 1, &self->second);
        }
    }
}
