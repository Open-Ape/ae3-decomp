#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);

/* Returns the robot's stored destination to the movement action. */
s128 enemy_MonkeyRobotMoveGuide_getTarget(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), s128 *, 0x7A0);
}
