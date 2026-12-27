#include "common.h"

/* Entry of the start-up list that prepares the static objects of this file. */
void captionKeeper_runInitStatics(void) {
    captionKeeper_initStatics(1, 0xFFFF);
}
