#include "common.h"
#include "m2c_macros.h"

/* Orders paused music to go on. */
void BgmTask_resume(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s8 *, 0xB) = 1;
}
