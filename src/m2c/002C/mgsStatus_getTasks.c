#include "common.h"
#include "m2c_macros.h"

extern void *D_00693A1C;

/* Gives the task list to which the status display belongs, or 0 if there is no display; further displays are added to
 * it. */
s32 mgsStatus_getTasks(void) {
    s32 var_v0;

    var_v0 = 0;
    if (D_00693A1C != NULL) {
        var_v0 = M2C_FIELD(D_00693A1C, s32 *, 0x29C);
    }
    return var_v0;
}
