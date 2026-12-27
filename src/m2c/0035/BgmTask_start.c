#include "common.h"
#include "m2c_macros.h"

/* Orders the start of the music; it begins in the next update. */
void BgmTask_start(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s8 *, 8) = 1;
}
