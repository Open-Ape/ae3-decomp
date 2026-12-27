#include "common.h"

/* Runs the shield name initializer during program startup. */
void shi_shield_runInitStatics(void) {
    shi_shield_initStatics(1, 0xFFFF);
}
