#include "common.h"
#include "m2c_macros.h"

M2C_UNK shieldRobot_initStatics(M2C_UNK, M2C_UNK);
struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Runs the shield robot name and motion table initializer at startup. */
void shieldRobot_runInitStatics(void) {
    shieldRobot_initStatics(1, 0xFFFF);
}
