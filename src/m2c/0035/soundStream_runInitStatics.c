#include "common.h"

/* Makes the global object of the sound streams when the program starts. */
void soundStream_runInitStatics(void) {
    soundStream_initStatics(1, 0xFFFF);
}
