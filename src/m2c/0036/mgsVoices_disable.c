#include "common.h"

extern s8 D_006981A4;

/* Gives the monkeys their normal sounds again when an area of Mesal Gear Solid ends or the sound system stops. */
void mgsVoices_disable(void) {
    D_006981A4 = 0;
}
