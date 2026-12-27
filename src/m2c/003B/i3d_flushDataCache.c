#include "common.h"
#include "m2c_macros.h"

void FlushCache(s32);

/* Writes the data cache back to memory, so that a DMA transfer which starts next reads the finished packets. */
s32 i3d_flushDataCache(void) {
    FlushCache(0);
    return 0;
}
