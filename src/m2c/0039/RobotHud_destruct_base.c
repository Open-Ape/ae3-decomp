#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
M2C_UNK RobotDisplay_unload(s32);
s32 RobotDisplay_get(M2C_UNK);

/* Destructor for derived classes: frees the pictures of the robot's display. */
void RobotHud_destruct_base(void) {
    RobotDisplay_unload(RobotDisplay_get(0));
}
