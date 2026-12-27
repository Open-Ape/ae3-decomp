#include "common.h"
#include "m2c_macros.h"
#include "game/entity/parts.h"

unsigned char stage_isSnakeGame(void);
void *getPlayer(void);
void screenFade_hideBars(void);
void StatusEnergy_fadeTo(void *, f32, f32);
void GadgetButtons_fadeTo(void *, f32, f32);
void mgsStatus_setVisible(u8);
void vehicleMarker_hideForFrames(s32);
s32 DemoCameraPlayer_update(void *);
extern void *D_006A3318;
extern void *gadgetButtons_instance;
extern s128 D_006DFE20; /* Moves the camera intro on by one frame; returns 0 at its end, after displays and player have been released again. */
/* "player" */

s32 StageIntroEvent_isRunning(void *arg0) {
    s32 var_v0;
    Entity *player;
    PlayerPart *playerPart;

    if (DemoCameraPlayer_update(arg0 + 0xA0) != 0) {
        M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) (M2C_FIELD(arg0, s32 *, 0x1A0) + 1);
        vehicleMarker_hideForFrames(0x3C);
        var_v0 = 1;
    } else {
        if (stage_isSnakeGame() == 0) {
            StatusEnergy_fadeTo(D_006A3318, 1.0f, 0.083f);
            GadgetButtons_fadeTo(gadgetButtons_instance, 1.0f, 0.083f);
        } else {
            mgsStatus_setVisible(1U);
        }
        screenFade_hideBars();
        player = getPlayer();
        playerPart = player->vtable->query(player, D_006DFE20);
        playerPart->vtable->hold(playerPart, 0, 0);
        playerPart->vtable->virtual_0C(playerPart, 1);
        var_v0 = 0;
    }
    return var_v0;
}
