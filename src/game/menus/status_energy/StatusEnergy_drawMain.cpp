/*
 * Draws the full display, the layout "cs_main": decides which parts are visible. Called by StatusEnergy_draw as soon as the
 * player can transform.
 *
 * matching device: the folder has the option -fforce-addr, which keeps addresses in registers.
 */
#include "game/menus/status_energy_internal.h"

/* A stock that the player does not have yet is not drawn at all, an empty one without its light. */
static ALWAYS_INLINE void hideStocks(StatusEnergy *self, StatusValues *values)
{
    for (s32 i = 0; i < FORM_STOCKS; ++i) {
        if (i < values->stocks) {
            if (i >= self->fullStocks)
                Layout_clearPictureFlags(self->layout, self->stockLights[i], SPRITE_DRAWN);
        } else {
            Layout_clearPictureFlags(self->layout, self->stockBacks[i], SPRITE_DRAWN);
            Layout_clearPictureFlags(self->layout, self->stockNumbers[i], SPRITE_DRAWN);
            Layout_clearPictureFlags(self->layout, self->stockBoxes[i], SPRITE_DRAWN);
            Layout_clearPictureFlags(self->layout, self->stockLights[i], SPRITE_DRAWN);
        }
    }
}

extern "C" void StatusEnergy_drawMain(StatusEnergy *self)
{
    if (gameMode_isTutorial() && !gameMode_isKnightTutorialStart())
        return;

    /* everything is drawn in this frame, and then the parts that do not fit are taken out */
    StatusValues *values = statusValues_get();
    PlayerStatus *player = &playerStatus;
    Layout_setFlags(self->layout, SPRITE_DRAWN_NOW);
    Layout_clearPictureFlags(self->layout, self->gaugeEffect, SPRITE_DRAWN);
    Layout_clearPictureFlags(self->layout, self->pink, SPRITE_DRAWN);

    /* while the gauge is full it flashes with blending 0, otherwise once with 4 like the rest */
    if (!player->items.costume) {
        if (self->stockPart >= 1.0f) {
            Layout_setPictureBlend(self->layout, self->gaugeFlash, 0);
            self->flashesOnce = false;
        } else if (!self->flashesOnce) {
            Layout_clearPictureFlags(self->layout, self->gaugeFlash, SPRITE_DRAWN);
        } else {
            Layout_setPictureBlend(self->layout, self->gaugeFlash, 4);
        }
    } else if (values->formTime <= values->formTimeLeft) {
        Layout_setPictureBlend(self->layout, self->gaugeFlash, 0);
    } else {
        if (!self->flashesOnce)
            Layout_clearPictureFlags(self->layout, self->gaugeFlash, SPRITE_DRAWN);
        Layout_setPictureBlend(self->layout, self->gaugeFlash, 4);
    }

    /* no flash while the gauge turns */
    f32 frame = self->formChangeTime;
    s32 started = frame > 0.0f;
    s32 running = frame < self->layout->data->length - 1.0f;
    if (started & running)
        Layout_clearPictureFlags(self->layout, self->gaugeFlash, SPRITE_DRAWN);

    if (!player->items.costume) {
        Layout_clearPictureFlags(self->layout, self->gaugeTimer, SPRITE_DRAWN);
        if (self->iconTime <= 0.0f)
            Layout_clearPictureFlags(self->layout, self->quickIcon, SPRITE_DRAWN);
    } else {
        Layout_clearPictureFlags(self->layout, self->gaugePower, SPRITE_DRAWN);
    }

    /* the gauge turns: the second half already belongs to the other side */
    if (player->items.costume) {
        f32 last = self->layout->data->length - 1.0f;
        if (!(last <= self->formChangeTime)) {
            if (self->formChangeTime >= last * 0.5f)
                self->showsPower = false;
            Layout_clearPictureFlags(self->layout, self->gaugeChange, SPRITE_DRAWN);
        }
    } else if (!(self->formChangeTime <= 0.0f)) {
        if (self->formChangeTime <= (self->layout->data->length - 1.0f) * 0.5f)
            self->showsPower = true;
        Layout_clearPictureFlags(self->layout, self->gaugeChange, SPRITE_DRAWN);
    }

    /* the clock blinks as long as the time has not begun to run */
    if (player->items.costume && values->formTime <= values->formTimeLeft
        && !(self->flashTime <= self->lastFrame * 0.15f) && !(self->lastFrame * 0.85f <= self->flashTime)) {
        Layout_clearPictureFlags(self->layout, self->digits[0], SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->digits[1], SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->digits[2], SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->digits[3], SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->digits[4], SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->digitBases[0], SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->digitBases[1], SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->digitBases[2], SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->digitBases[3], SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->digitBases[4], SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->colon, SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->colonBase, SPRITE_DRAWN);
        Layout_clearPictureFlags(self->layout, self->pink, SPRITE_DRAWN);
    }
    hideStocks(self, values);
}
