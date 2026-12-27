#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*ShotLauncher_vtable)(M2C_UNK **, M2C_UNK);

/* Returns 2 immediately so the action skips the strike and starts the success scene. */
s32 SimpleCatch_updateApproach(void) {
    return 2;
}
