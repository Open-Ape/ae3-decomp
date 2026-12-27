#include "common.h"
#include "m2c_macros.h"

/* Returns the aim threshold for a pending parry, also used to select the odds of a special escape. */
f32 CatchTarget_Monkey_getParryThreshold(void *arg0) {
    return M2C_FIELD(arg0, f32 *, 0x84);
}
