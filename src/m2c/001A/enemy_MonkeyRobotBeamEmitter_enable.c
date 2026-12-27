#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Enables twin beam fire when the idle targeting checks succeed. */
void enemy_MonkeyRobotBeamEmitter_enable(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0x10) = 1;
}
