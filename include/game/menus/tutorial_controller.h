#ifndef GAME_MENUS_TUTORIAL_CONTROLLER_H
#define GAME_MENUS_TUTORIAL_CONTROLLER_H

/*
 * The model of the controller that the tutorial shows beside its texts. The texts themselves run it: they contain tags for the
 * controller and for the speaker of a call (TextLabel_stepCommand), and the object textTagHandler does what a tag says:
 *
 *   open            makes the controller, which moves to its place
 *   close           takes it away
 *   rot...          turns it: to "rot_r1" or "rot_l1" (so that these buttons are seen, probably), or back with "rot_reset"
 *   another name    the model plays the motion "ui_3dpad_" + name
 */
#include "game/entity/TutoControllerEntity.h"

/* The object that the tags of the texts are given to. It has no data. */
struct TextTagHandler {
    const void **vtable;                /* onController, onSpeaker */

    TextTagHandler();
};

extern "C" {
extern TextTagHandler *textTagHandler;

TutoControllerEntity *TutoControllerEntity_create();
void tutoController_setMotion(simd::Octaword motion);
void tutoController_close();
void tutoController_turnTo(simd::Octaword pose);

void TextTagHandler_onController(TextTagHandler *self, simd::Octaword tag);
void TextTagHandler_onSpeaker(TextTagHandler *self, const simd::Octaword *speaker);
}

#endif
