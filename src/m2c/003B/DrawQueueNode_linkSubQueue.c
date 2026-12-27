#include "common.h"
#include "m2c_macros.h"

M2C_UNK DrawQueue_linkIntoChain();
extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Step of a node that stands for a whole other queue: sorts that queue and links its packets into the chain at this
 * place. */
s32 DrawQueueNode_linkSubQueue(s32 arg0, void *arg1) {
    DrawQueue_linkIntoChain(arg0, M2C_FIELD(arg1, s32 *, 0x10));
    return 0;
}
