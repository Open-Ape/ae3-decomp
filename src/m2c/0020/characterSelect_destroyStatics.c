#include "common.h"

/* Destroys the static objects of the choice of the character when the program ends. */
void characterSelect_destroyStatics(void) {
    characterSelect_initStatics(0, 0xFFFF);
}
