#include "common.h"
#include "m2c_macros.h"

/* Number of bytes that a text takes up in the queue: 48 plus the room for its characters. */
s32 DebugPrimitive_Text_getSize(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x24) + 0x30;
}
