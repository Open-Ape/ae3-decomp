#include "common.h"

extern s8 D_006999A0;

/* Asks for the guide signs to be faded out in this frame; called in every frame of the pause and of films. */
void guide_hide(void) {
    D_006999A0 = 1;
}
