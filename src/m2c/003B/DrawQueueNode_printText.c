#include "common.h"
#include "m2c_macros.h"

s32 i3d_print();
extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Step of a node that prints a text when the queue reaches it, probably for finding errors in the order of drawing. */
s32 DrawQueueNode_printText(s32 arg0, void *arg1) {
    i3d_print(M2C_FIELD(arg1, s32 *, 0x10));
    return 0;
}
