#include "common.h"
#include "m2c_macros.h"

/* Gives the target a chance to resolve any pending parry when the catch action is destroyed. */
void CatchTarget_end(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void **), 0x24)(arg0);
}
