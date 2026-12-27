#include "common.h"

/* Destroys the global object of the sound streams when the program ends. */
void soundStream_destroyStatics(void) {
    soundStream_initStatics(0, 0xFFFF);
}
