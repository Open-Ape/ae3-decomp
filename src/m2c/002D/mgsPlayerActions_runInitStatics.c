#include "common.h"

/* Entry of the start-up list for the static objects of this file. */
void mgsPlayerActions_runInitStatics(void) {
    mgsPlayerActions_initStatics(1, 0xFFFF);
}
