#include "common.h"
#include "m2c_macros.h"

M2C_UNK groundEnemy_initStatics(M2C_UNK, M2C_UNK);

/* Runs the ground enemy file's static initialization before gameplay. */
void groundEnemy_runInitStatics(void) {
    groundEnemy_initStatics(1, 0xFFFF);
}
