#include "common.h"

/* Entry in the start-up list that prepares the static objects of this file. */
void mgsPlayStatus_runInitStatics(void) {
    mgsPlayStatus_initStatics(1, 0xFFFF);
}
