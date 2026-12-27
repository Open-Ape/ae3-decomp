#include "common.h"
#include "m2c_macros.h"

/* Runs the chosen order each frame and ends together with it. */
s32 OrderWhich_run(void *arg0) {
    void **temp_a0;

    temp_a0 = M2C_FIELD(arg0, void ***, 0x78);
    return M2C_FIELD(*temp_a0, s32 (**)(void **), 4)(temp_a0) & 0xFF;
}
