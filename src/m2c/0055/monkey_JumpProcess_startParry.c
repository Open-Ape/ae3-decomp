#include "common.h"
#include "m2c_macros.h"

/* The player strikes during a jump: in the air the monkey cannot dodge, otherwise the process above decides. */
s32 monkey_JumpProcess_startParry(void *arg0, s32 arg1, s32 arg2) {
    return (M2C_FIELD(arg0, u8 *, 0x74) != 0) ? 0 : arg2;
}
