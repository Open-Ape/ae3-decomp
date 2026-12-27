#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK RobotCamera_vtable;

/* Destructor of the camera behind the robot that also frees its memory. */
void RobotCamera_delete(M2C_UNK **arg0) {
    *arg0 = &RobotCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
