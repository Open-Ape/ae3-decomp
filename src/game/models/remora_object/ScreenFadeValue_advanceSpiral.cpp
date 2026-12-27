/*
 * One step of ScreenFade::spiral. 1 while the value lies between 0 and 1. At the end it calls two functions of the screen,
 * probably because the picture is black from then on.
 *
 * The function is in a file of its own because of the place of its constant behind those of remora_object.cpp. The classes: include/game/models/remora_object.h.
 */
#include "common.h"

extern "C" s32 screen_setCopyOff(s32);
extern "C" s32 screen_setMixByAlpha(s32);
extern "C" void screen_setShare(s64);

struct ScreenFadeValue {
    f32 value;
    f32 step;
};

extern "C" s32 ScreenFadeValue_advanceSpiral(ScreenFadeValue *self) {
    s32 moves;

    if (self->value == 0.0f) {
        screen_setCopyOff(0);
    }
    if (self->value == 1.0f) {
        return 0;
    }
    self->value = (self->value + self->step) >? 0.0f <? 1.0f;
    if (self->value >= 1.0f) {
        screen_setMixByAlpha(0);
        screen_setShare(0x80);
    }
    moves = 0;
    if (0.0f < self->value && self->value < 1.0f) {
        moves = 1;
    }
    return moves;
}
