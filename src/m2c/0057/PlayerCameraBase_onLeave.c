#include "common.h"
#include "m2c_macros.h"

/* Calls the outgoing camera's stop method before the next camera starts. */
void PlayerCameraBase_onLeave(void **arg0) {
    M2C_FIELD(*arg0, void (**)(void *), 0x24)(arg0);
}
