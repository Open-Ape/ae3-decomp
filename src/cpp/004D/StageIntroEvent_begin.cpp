#include "common.h"
#include "game/entity/parts.h"

/* Layouts inferred from the matrix copies, the two byte flags and the virtual calls. */
struct Matrix { u128 rows[4]; };
struct Params {
    Matrix a, b;
    f32 y, x;
    bool first, second;
};
struct Object {
    u8 pad[0x10];
    Matrix a, b;
    f32 x, y;
    u8 gap[8];
    u8 data[256];
    s32 state;
};
extern "C" {
s32 stage_isSnakeGame(void);
Entity *getPlayer(void);
void screenFade_showBars(u8);
void screenFade_fromLast(f32);
void StatusEnergy_fadeTo(void *, f32, f32);
void GadgetButtons_fadeTo(void *, f32, f32);
void mgsStatus_setVisible(u8);
void DemoCameraSettings_construct(Params *);
void DemoCameraPlayer_start(void *, Params *);
extern void *D_006A3318;
extern void *gadgetButtons_instance;
extern u128 D_006DFE20; /* Starts the camera intro of a stage: fades in, shows bars, hides the status displays, holds the player and starts the
 * first camera motion. */
/* "player" */

void StageIntroEvent_begin(Object *self)
{
    self->state = 0;
    screenFade_fromLast(0.5f);
    if (!stage_isSnakeGame()) {
        StatusEnergy_fadeTo(D_006A3318, 0.0f, 1.0f);
        GadgetButtons_fadeTo(gadgetButtons_instance, 0.0f, 1.0f);
    } else {
        mgsStatus_setVisible(0);
    }
    const bool enabled = true;
    screenFade_showBars(enabled);
    PlayerPart *playerPart = (PlayerPart *)getPlayer()->query(D_006DFE20);
    playerPart->vtable->hold(playerPart, 1, 0);
    playerPart->vtable->virtual_0C(playerPart, 0);
    Params params;
    DemoCameraSettings_construct(&params);
    params.first = params.second = enabled;
    params.a = self->a;
    params.b = self->b;
    params.x = self->x;
    params.y = self->y;
    DemoCameraPlayer_start(self->data, &params);
}
}
