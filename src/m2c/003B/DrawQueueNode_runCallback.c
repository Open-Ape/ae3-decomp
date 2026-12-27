#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Step of a node that calls a function with two arguments; a result other than 0 ends the walk over the queue. */
s32 DrawQueueNode_runCallback(s32 arg0, void *arg1) {
    return M2C_FIELD(arg1, s32 (**)(s32, s32), 0x10)(M2C_FIELD(arg1, s32 *, 0x14), M2C_FIELD(arg1, s32 *, 0x18)) != 0;
}
