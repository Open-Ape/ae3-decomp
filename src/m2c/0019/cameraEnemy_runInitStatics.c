#include "common.h"
#include "m2c_macros.h"

M2C_UNK cameraEnemy_initStatics(M2C_UNK, M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Runs the camera enemy's static initializer at program startup. */
void cameraEnemy_runInitStatics(void) {
    cameraEnemy_initStatics(1, 0xFFFF);
}
