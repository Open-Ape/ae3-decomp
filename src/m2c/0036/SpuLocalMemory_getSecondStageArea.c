#include "common.h"
#include "m2c_macros.h"

/* Returns the address 102400 bytes after the start of the stage's sound memory; not used. */
s32 SpuLocalMemory_getSecondStageArea(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0xC) + 0x19000;
}
