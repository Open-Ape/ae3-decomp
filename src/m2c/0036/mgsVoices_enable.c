#include "common.h"

extern s8 D_006981A4;

/* Lets the monkeys use the sounds made for Mesal Gear Solid; called when an area of that minigame is loaded. */
void mgsVoices_enable(void) {
    D_006981A4 = 1;
}
