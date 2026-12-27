#include "common.h"
#include "m2c_macros.h"

/* Orders a pause of the music; it keeps its place. */
void BgmTask_pause(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s8 *, 0xA) = 1;
}
