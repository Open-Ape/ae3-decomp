#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_setOptions(s32, M2C_UNK *, M2C_UNK, M2C_UNK);
extern M2C_UNK D_00733F50;

/* Would make the puppet's motion jump ahead to its END label after an attack move; Impulse prepares this callback but
 * never installs it. */
void ShieldRobot_ImpulseMoveContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    Puppet_setOptions(M2C_FIELD(arg2, s32 *, 0x20), &D_00733F50, 0, 0);
}
