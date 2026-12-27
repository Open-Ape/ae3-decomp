#include "common.h"
#include "m2c_macros.h"

int SpuMemTask_releaseNothing();

/* Called when the task of a block of sound memory ends; it has no effect, so the memory stays reserved. */
void SpuMemTask_end(void *arg0) {
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), s32 *, 4) == 0) {
        /* always 0; the original leaves the result register open on the other path */
        SpuMemTask_releaseNothing();
    }
}
