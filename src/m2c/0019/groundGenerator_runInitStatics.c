#include "common.h"

/* Runs the ground generator's static initializer at program startup. */
void groundGenerator_runInitStatics(void) {
    groundGenerator_initStatics(1, 0xFFFF);
}
