#include "common.h"
#include "m2c_macros.h"

M2C_UNK senses_setHides(s32, M2C_UNK);
s32 monkey_RouteProcess_updateStep(void *arg0, void *arg1, s32 *arg2, s32 arg3);

/* Runs the current step of the route; at the end it notes that the monkey no longer hides. */
s32 monkey_RouteProcess_update(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = monkey_RouteProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
    if (temp_v0 != 0) {
        senses_setHides(M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x20), 0);
    }
    return temp_v0;
}
