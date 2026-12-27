#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK EntityVisitor_vtable;

/* Destructor of the search for the robot's target that also frees its memory. */
void RobotTargetFinder_delete(M2C_UNK **arg0) {
    *arg0 = &EntityVisitor_vtable;
    operator_delete(arg0);
}
