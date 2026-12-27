#include "common.h"

/* Requests initialization of the enemy system at program startup. */
void enemySystem_runInitStatics(void) {
    enemySystem_initStatics(1, 0xFFFF);
}
